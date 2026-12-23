#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

/* One entry of a layout table (0x40 bytes): the place and the picture of a
 * widget, as EditorButtonLayout of wwdiy/microgame_editor.h. */
typedef struct WidgetLayout {
    s16 field0;
    s16 x;
    s16 y;
    u8 halfWidth;
    u8 halfHeight;
    s16 animation;
} WidgetLayout;

extern WidgetLayout EnterGraphicsZoomedEditMode_data_02200628;  /* entry of toolPanel[2] */
extern WidgetLayout EnterGraphicsZoomedEditMode_data_022042c4;  /* entry of buttons[5], the piece edit button */
extern s16 gGraphicsLastTool;
extern s16 gGraphicsEditColor;
extern s32 gGraphicsEditFrame;
extern u8 str_Menu_GTG_ov017[];  /* Menu/GTG */
extern u8 str_GTGEODir0_NCGR[];
extern u8 gSound[];
extern u32 gGraphicsColorPage;
extern u32 gGraphicsEditTarget;
s32 IsSaveFlag2ClearOrEditLocked(void);
s32 FinishGraphicsToolStep_021f4ea4(GraphicsEditor *);
s32 GetOwnPiecePixels(GraphicsEditor *, s32 item);
void SetRomDirectory(const void *);
void PlayMusicOnce(void *, s32);
void StopMusic(void *, s32);
void SetSpriteAnimationIndex(void *image, s16 animation);
void SetControlVisibility(void *, s32);
void SetMotionReverse(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void SelectRadioButton(void *group, s16 index);
void ShowButtonStateAndPlaySound(void *, void *, u8, s32, s32);
void ShowTimedButtonHint(void *, void *, s32, s32);
void StartWidgetMotionPath(void *, s16 animation, s16 x, s16 y, s16 toX, s16 toY);
void ShowMessageBarText(void *, s32);
void ResetGraphicsCanvasForAssetType(GraphicsEditor *, s32 frame, s32 data);
void ApplyGraphicsEditorToolMode(GraphicsEditor *);
void DrawPatternToolIcon(GraphicsEditor *, s32 vramTarget);
void ApplyGraphicsSelection(GraphicsEditor *);
void RenderColorButtonIcons(GraphicsEditor *);
void LoadImageResourceToSprite(GraphicsEditor *, const void *);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *);
void ClearEditorUndo(GraphicsEditor *);
void UpdateOptionToolIcon(GraphicsEditor *);
void WriteCanvasToEditTarget(GraphicsEditor *);

/* Byte 0x20 of a widget (GraphicsWidget.touchDisabled is bit 7). */
#define FLAGS20(widget) (((u8 *) (widget))[0x20])
#define COLORS_PER_PAGE 14
#define STAMPS_PER_PAGE 11
#define TOOL_MEDIUM_PEN 1
/* The blank colour of the canvas, entry 17 of both BG palettes. */
#define BLANK_PALETTE_ENTRY 17

#pragma always_inline on
static inline s32 IsComicPanelEdited(void) {
    s32 isComic = 1;
    if (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL && gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART) {
        isComic = 0;
    }
    return isComic;
}
static inline s32 GetLargePieceOffset(s32 large) { return large ? 2 : 0; }

/* Press handler of the piece edit button: starts "Palette Edit Mode" (a 16 x
 * 16 pattern of the colour buttons) or, with the stamp tool, "Stamp Edit
 * Mode" (a 64 x 64 stamp of the player's own), messages 0xF0031 and 0xF0032.
 * It puts a lifted selection down, ends the running tool step and stores
 * the picture, remembers page, view and tool for ExitGraphicsZoomedEditMode,
 * loads the piece into the canvas (at zoom 8 or 1 at least) and selects the
 * thin pen (pattern) or the medium one (stamp). The colour page goes back to the plain colours; in a
 * comic the two plain colours are the only ones left to pick. The piece edit
 * button gives way to the sprite toolCursors[4], which slides to the tool
 * panel, and other music plays. */
void EnterGraphicsZoomedEditMode(GraphicsEditor *editor, GraphicsWidget *button) {
    s16 tool;
    s32 isComic;
    s32 ownPages;
    s32 sound;
    s32 color;
    s32 rows;
    u32 zoomMin;
    u8 large;

    if (editor->toolGroup.selected == GRAPHICS_TOOL_STAMP) {
        large = 1;
    } else {
        large = 0;
    }
    editor->subEditLarge = large;
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    if (editor->subEditLarge == 0) {
        editor->savedOptionPage = editor->optionPage;
        editor->patternsChanged = 1;
        isComic = IsComicPanelEdited();
        rows = editor->images2524[0].heightTiles;
        if (isComic) {
            ownPages = 1;
        } else {
            ownPages = 2;
        }
        /* the own patterns are the last pages: one in a comic, else two */
        editor->subEditItem = ((gGraphicsColorPage - (rows / 2 - ownPages)) * COLORS_PER_PAGE) + gGraphicsEditColor;
    } else {
        editor->savedStampPage = editor->stampPage;
        editor->stampsChanged = 1;
        editor->subEditItem = (editor->stampItemPage * STAMPS_PER_PAGE) + editor->stampItem;
    }
    WriteCanvasToEditTarget(editor);
    zoomMin = 1;
    editor->subEdit = 1;
    editor->viewX = 0;
    editor->viewY = 0;
    if (editor->subEditLarge == 0) {
        zoomMin = 8;
    }
    editor->zoomMin = zoomMin;
    editor->savedZoom = editor->zoom;
    editor->savedTargetScrollX = editor->targetScrollX;
    editor->savedTargetScrollY = editor->targetScrollY;
    ResetGraphicsCanvasForAssetType(editor, gGraphicsEditFrame, GetOwnPiecePixels(editor, editor->subEditItem));
    editor->optionPage = 0;
    if (gGraphicsColorPage != 0) {
        gGraphicsColorPage = 0;
        gGraphicsEditColor = 0;
    }
    if (editor->subEditLarge != 0) {
        SetSpriteAnimationIndex(editor->buttons[21].image, 0xF0);
        SetRomDirectory(str_Menu_GTG_ov017);
        LoadImageResourceToSprite(editor, str_GTGEODir0_NCGR);
        UpdateOptionToolIcon(editor);
        SetMotionReverse(&editor->toolPanel[4], 0);
    }
    DrawPatternToolIcon(editor, 0x38);
    RenderColorButtonIcons(editor);
    gGraphicsLastTool = editor->toolGroup.selected;
    editor->savedTool = editor->previousTool;
    if (editor->subEditLarge != 0) {
        tool = TOOL_MEDIUM_PEN;
    } else {
        tool = 0;
    }
    SelectRadioButton(&editor->toolGroup, tool);
    ApplyGraphicsEditorToolMode(editor);
    {
        WidgetLayout *from = &EnterGraphicsZoomedEditMode_data_022042c4;
        WidgetLayout *to = &EnterGraphicsZoomedEditMode_data_02200628;
        u32 animation = 1 + from->animation + GetLargePieceOffset(editor->subEditLarge);
        s16 x = from->x;
        s16 toY = to->y;
        /* from the button on the bottom screen (192 lines lower) to the top one */
        StartWidgetMotionPath(&editor->toolCursors[4], animation, x, 192 + from->y, to->x, toY);
    }
    SetControlVisibility(button, 0);
    FLAGS20(button) |= 0x80;
    if (editor->subEditLarge != 0) {
        sound = 3;
    } else {
        sound = 1;
    }
    ShowButtonStateAndPlaySound(editor, button, 0U, sound, 0);
    ShowMessageBarText(editor, 0);
    ShowTimedButtonHint(editor, button, (s32) editor->subEditLarge, 0);
    ClearEditorUndo(editor);
    GRAPHICS_WIDGET_ACTIVE_BYTE(&editor->buttons[BUTTON_UNDO]) = (GRAPHICS_WIDGET_ACTIVE_BYTE(&editor->buttons[BUTTON_UNDO]) & ~1) | 1;
    SetEntryAnimation(&editor->buttons[3], 0, 0);
    GRAPHICS_WIDGET_ACTIVE_BYTE(&editor->toolPanel[1]) = (GRAPHICS_WIDGET_ACTIVE_BYTE(&editor->toolPanel[1]) & ~1) | 1;
    editor->toolCursors[0].x = 128;
    editor->toolCursors[0].y = 96;
    DrawGraphicsEditorBrushPanel_021f33b0(editor);
    *(s32 *)((u8 *)&gScreens[SCREEN_SUB] + 0x70) = 1;
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
        StopMusic(gSound, 0x10);
        /* isMarioPaint: the game is named "Mario Paint" */
        if (editor->isMarioPaint == 0) {
            PlayMusicOnce(gSound, 0x166);
        } else {
            PlayMusicOnce(gSound, 0x14C);
        }
    }
    isComic = IsComicPanelEdited();
    if ((isComic != 0) && (editor->subEditLarge == 0)) {
        for (color = 2; color < COLORS_PER_PAGE; color++) {
            SetControlVisibility(&editor->colorButtons[color], 0);
        }
    }
    /* the blank colour of a piece */
    gPalettes[PALETTE_MAIN_BG].colors[BLANK_PALETTE_ENTRY] = 0xFFF8;
    gPalettes[PALETTE_SUB_BG].colors[BLANK_PALETTE_ENTRY] = 0xFFF8;
}
