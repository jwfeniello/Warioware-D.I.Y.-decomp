typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;
#include "wwdiy/graphics_editor.h"

extern "C" {
void ShowButtonStateAndPlaySound(GraphicsEditor *editor, int a, int b, int c, int d);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);
int GetOwnPiecePixels(GraphicsEditor *editor, s32 v);
void ReadPackedTileRegion(GraphicsCanvas *c, int v);
int _s32_div_f(int num, int den);
void SelectRadioButton(void *a, s16 b);
void RenderColorButtonIcons(GraphicsEditor *editor);
void LoadStampSheetAndRenderIcons(GraphicsEditor *editor);
int GetGraphicsEditTargetData(GraphicsEditor *editor, s32 a, s32 b);
void ResetGraphicsCanvasForAssetType(GraphicsEditor *editor, s32 a, int b);
void PlaceColorMark(GraphicsEditor *editor);
void ApplyGraphicsEditorToolMode(GraphicsEditor *editor);
void ShowMessageBarText(GraphicsEditor *editor, int b);
int GetMessageString(void *a, int b);
void ShowBarTextThenDefault(GraphicsEditor *editor, int v);
void MoveMotionIntoPosition(void *a);
/* The scene as a class whose second base is its control at 0x38. */
struct Pad38 { u8 pad[0x38]; };
struct Base38 { u8 x; };
struct Obj38 : Pad38, Base38 {};
void MoveLeftThen(void *a, int b, int c, Base38 *d, u64 e);
void LoadBackgroundBehindObject(GraphicsEditor *editor);
void ClearEditorUndo(GraphicsEditor *editor);
void SetCanvasFrameSprites(GraphicsEditor *editor);
int IsGraphicsEditTargetPart(GraphicsEditor *editor);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *editor);
void FillTilemapRange(void *a, int b);
int IsSaveFlag2ClearOrEditLocked(void);
void StopMusic(void *a, int b);
void PlayMusicOnce(void *a, int b);
void SetControlVisibility(void *a, int b);

extern s32 gGraphicsEditFrame;
extern s32 gGraphicsEditTarget;
extern s32 gGraphicsColorPage;
extern s16 gGraphicsEditColor;
extern s16 gGraphicsLastTool;
extern u8 gMessageBank[];
extern u32 gNoCallback[];
extern u8 gMainBg1[];
/* The screen settings (ScreenSettings in wwdiy/microgame_play.h), 0x128
 * bytes per screen: +0x198 is word 0x70 of the sub screen's (meaning unknown). */
extern u8 gScreens[];
#define SUB_SCREEN_WORD_70 (0x128 + 0x70)
extern u8 gSound[];
extern u8 *gPalettes[];
}

#define IS_G (gGraphicsEditTarget == 2 || gGraphicsEditTarget == 5)
/* The surface being drawn on. */
#define CURRENT_CANVAS (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])
/* Division helper: quotient in r0, remainder in r1. */
#define DIVMOD(n, d) (((u64(*)(int, int))_s32_div_f)((n), (d)))
#define REM(n, d) ((s32)(DIVMOD(n, d) >> 32))

/* Press handler that ends a piece edit (subEdit). Finishes the running
 * step and writes the canvas back into the piece (subEditItem). A pattern
 * selects its colour and pattern page again (gGraphicsEditColor,
 * gGraphicsColorPage, colorGroup); a stamp selects the last stamp category,
 * its page and item. Then restores zoom (zoomMin 1), scroll position, tool
 * (the stored gGraphicsLastTool, or the stamp tool after a stamp) and the
 * main canvas, shows the exit prompt (0xF006B + subEditLarge), slides in
 * widget 4 of toolCursors, sets up the panels and menu sounds, and shows
 * colour buttons 2-13 on a record slot. */
extern "C" void ExitGraphicsZoomedEditMode(GraphicsEditor *editor, int button)
{
    int i;

    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    {
        int v = GetOwnPiecePixels(editor, editor->subEditItem);
        ReadPackedTileRegion(CURRENT_CANVAS, v);
    }

    if (editor->subEditLarge == 0) {
        int margin = IS_G ? 1 : 2;
        { int q = _s32_div_f(editor->subEditItem, 0xe); gGraphicsColorPage = q + ((s32)((u32)editor->images2524[0].heightTiles >> 1) - margin); }
        gGraphicsEditColor = (s16)REM(editor->subEditItem, 0xe);
        editor->optionPage = editor->savedOptionPage;
        SelectRadioButton(&editor->colorGroup, editor->optionPage == gGraphicsColorPage ? gGraphicsEditColor : -1);
        RenderColorButtonIcons(editor);
    } else {
        editor->stampItemPage = _s32_div_f(editor->subEditItem, 0xb);
        editor->stampItem = (s16)REM(editor->subEditItem, 0xb);
        editor->stampPage = editor->savedStampPage;
        SelectRadioButton(&editor->stampCategoryGroup, IS_G ? 4 : 3);
        SelectRadioButton(&editor->pageItemGroup, editor->stampPage == editor->stampItemPage ? editor->stampItem : -1);
        LoadStampSheetAndRenderIcons(editor);
    }

    editor->subEdit = 0;
    editor->zoomMin = 1;
    editor->zoom = editor->savedZoom;
    editor->targetScrollX = editor->savedTargetScrollX;
    editor->targetScrollY = editor->savedTargetScrollY;
    ResetGraphicsCanvasForAssetType(editor, gGraphicsEditFrame, GetGraphicsEditTargetData(editor, gGraphicsEditTarget, gGraphicsEditFrame));
    PlaceColorMark(editor);
    editor->previousTool = editor->savedTool;
    if (editor->subEditLarge == 0)
        SelectRadioButton(&editor->toolGroup, gGraphicsLastTool);
    else
        SelectRadioButton(&editor->toolGroup, 6);
    ApplyGraphicsEditorToolMode(editor);
    ShowMessageBarText(editor, 0);
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, editor->subEditLarge + 0xf006b));
    MoveMotionIntoPosition(&editor->toolCursors[4]);
    MoveLeftThen(&editor->toolCursors[4], 0x20, 8, static_cast<Base38 *>((Obj38 *)editor), *(u64 *)gNoCallback);
    editor->toolCursors[4].active = 0;
    LoadBackgroundBehindObject(editor);
    ClearEditorUndo(editor);
    GRAPHICS_SET_ACTIVE(&editor->buttons[25], 1);
    editor->toolPanel[1].active = 0;
    SetCanvasFrameSprites(editor);
    if (IsGraphicsEditTargetPart(editor) == 0)
        DrawGraphicsEditorBrushPanel_021f33b0(editor);
    else
        FillTilemapRange(gMainBg1, 0);
    *(s32 *)(gScreens + SUB_SCREEN_WORD_70) = gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT ? 3 : 1;

    if (editor->subEditLarge == 0 && IsSaveFlag2ClearOrEditLocked()) {
        if (editor->toolGroup.selected == 5) {
            StopMusic(gSound, 0x10);
            PlayMusicOnce(gSound, editor->isMarioPaint ? 0x14b : 0x165);
        } else {
            StopMusic(gSound, 0x10);
            PlayMusicOnce(gSound, editor->isMarioPaint ? 0x10f : 0x164);
        }
    }

    {
    int g = IS_G ? 1 : 0;
    if (g) {
        for (i = 2; i < 14; i++)
            SetControlVisibility(&editor->colorButtons[i], 1);
    }
    }

    editor->subEditLarge = 0;
    *(u16 *)(gPalettes[1] + 0x22) = 0x6b2e;
    *(u16 *)(gPalettes[7] + 0x22) = 0x6b2e;
}
