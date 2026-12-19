/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterGraphicsZoomedEditMode ov017_021e8ef4_usa_optimizer_match
#define gGraphicsEditTarget target_021a2c94
#define EnterGraphicsZoomedEditMode_data_022042c4 target_022042c4
#define gSound target_020ca010
#define gGraphicsColorPage target_021a2bb4
#define EnterGraphicsZoomedEditMode_data_02200628 target_02200628
#define gGraphicsEditColor target_021a2b78
#define PlayMusicOnce target_02005f30
#define SetControlVisibility target_0200ea20
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditFrame target_021a2c88
#define str_Menu_GTG_ov017 target_022052c4
#define str_GTGEODir0_NCGR target_022054fc
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetOwnPiecePixels target_021f5f54
#define SetRomDirectory target_0200136c
#define StopMusic target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMotionReverse target_0200ee2c
#define SetEntryAnimation target_02011960
#define SelectRadioButton target_02011cc8
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowTimedButtonHint target_02037cf8
#define StartWidgetMotionPath target_02037d88
#define ShowMessageBarText target_02039324
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define ApplyGraphicsEditorToolMode target_021e6d18
#define DrawPatternToolIcon target_021efc38
#define ApplyGraphicsSelection target_021f1dd4
#define RenderColorButtonIcons target_021f20c4
#define LoadImageResourceToSprite target_021f293c
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define ClearEditorUndo target_021f34a4
#define UpdateOptionToolIcon target_021f4250
#define WriteCanvasToEditTarget target_021f51f4
#define gPalettes target_021a0a6c
#define gScreens target_020c94f4
/* NAMES END */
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
    s16 toY;
    s32 toX;
    s16 tool;
    s32 isComic;
    s32 ownPages;
    s32 sound;
    s32 isComicPattern;
    s32 largeOffset;
    s32 color;
    u32 rows;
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
        isComicPattern = 1;
        editor->savedOptionPage = editor->optionPage;
        editor->patternsChanged = 1;
        if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
            isComicPattern = 0;
        }
        rows = editor->images2524[0].heightTiles;
        if (isComicPattern != 0) {
            ownPages = 1;
        } else {
            ownPages = 2;
        }
        /* the own patterns are the last pages: one in a comic, else two */
        editor->subEditItem = ((gGraphicsColorPage - (((s32) (rows + (rows >> 0x1F)) >> 1) - ownPages)) * COLORS_PER_PAGE) + gGraphicsEditColor;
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
    toX = EnterGraphicsZoomedEditMode_data_02200628.x;
    toY = EnterGraphicsZoomedEditMode_data_02200628.y;
    if (editor->subEditLarge != 0) {
        largeOffset = 2;
    } else {
        largeOffset = 0;
    }
    /* from the button on the bottom screen (192 lines lower) to the top one */
    StartWidgetMotionPath(&editor->toolCursors[4], (s16) (EnterGraphicsZoomedEditMode_data_022042c4.animation + 1 + largeOffset), EnterGraphicsZoomedEditMode_data_022042c4.x, (s16) (EnterGraphicsZoomedEditMode_data_022042c4.y + 0xC0), toX, toY);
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
    isComic = 1;
    if ((gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL) && (gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL_PART)) {
        isComic = 0;
    }
    if ((isComic != 0) && (editor->subEditLarge == 0)) {
        color = 2;
        do {
            SetControlVisibility((void *) ((color * sizeof(GraphicsButton)) + (s32) editor->colorButtons), 0);
            color += 1;
        } while (color < COLORS_PER_PAGE);
    }
    /* stored as signed: 0xFFF8, the blank colour of a piece */
    *(s16 *) &gPalettes[PALETTE_MAIN_BG].colors[BLANK_PALETTE_ENTRY] = 0xFFF8;
    *(s16 *) &gPalettes[PALETTE_SUB_BG].colors[BLANK_PALETTE_ENTRY] = 0xFFF8;
}
