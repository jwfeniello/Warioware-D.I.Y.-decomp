/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitGraphicsZoomedEditMode ov017_021e80e4_usa_Function
#define SelectNodeEntry target_02011cc8
#define gGraphicsEditTarget target_021a2c94
#define _s32_div_f target_020b3f68
#define gGraphicsEditFrame target_021a2c88
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsEditColor target_021a2b78
#define ResetMenuSoundState target_02005f8c
#define StartScreenFadeOnce target_02005f30
#define gGraphicsLastTool target_020c0b5c
#define gPalettes target_021a0a6c
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetFrameTileDataPtr target_021f5f54
#define ReadPackedTileRegion target_01ff8ab0
#define RenderColorButtonIcons target_021f20c4
#define LoadStampSheetAndRenderIcons target_021f2358
#define GetGraphicsEditTargetData target_021f5ec8
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define PlaceColorMark target_021f35e0
#define ApplyGraphicsEditorToolMode target_021e6d18
#define SetWidgetValueAndAnimate target_02039324
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SaveWidgetPositionAndReset target_0200ee98
#define StartSlideInFromLeft target_0200f3b4
#define LoadBackgroundBehindObject target_021f2a18
#define ResetGraphicsFrameAnim target_021f34a4
#define SetCanvasFrameSprites target_021f43ec
#define IsGraphicsEditTargetPart target_021e3080
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define FillTilemapRange target_02008e20
#define IsSceneEnabled target_02039dbc
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define gMainBg1 target_021a0ae4
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long long u64;
#include "wwdiy/graphics_editor.h"

extern "C" {
void ActivateButtonAndPlaySound(GraphicsEditor *editor, int a, int b, int c, int d);
void ApplyGraphicsSelection(GraphicsEditor *editor);
void FinishGraphicsToolStep_021f4ea4(GraphicsEditor *editor);
int GetFrameTileDataPtr(GraphicsEditor *editor, s32 v);
void ReadPackedTileRegion(GraphicsCanvas *c, int v);
int _s32_div_f(int num, int den);
void SelectNodeEntry(void *a, s16 b);
void RenderColorButtonIcons(GraphicsEditor *editor);
void LoadStampSheetAndRenderIcons(GraphicsEditor *editor);
int GetGraphicsEditTargetData(GraphicsEditor *editor, s32 a, s32 b);
void ResetGraphicsCanvasForAssetType(GraphicsEditor *editor, s32 a, int b);
void PlaceColorMark(GraphicsEditor *editor);
void ApplyGraphicsEditorToolMode(GraphicsEditor *editor);
void SetWidgetValueAndAnimate(GraphicsEditor *editor, int b);
int GetMessageString(void *a, int b);
void SetPromptTextImmediate(GraphicsEditor *editor, int v);
void SaveWidgetPositionAndReset(void *a);
/* The scene as a class whose second base is its control at 0x38. */
struct Pad38 { u8 pad[0x38]; };
struct Base38 { u8 x; };
struct Obj38 : Pad38, Base38 {};
void StartSlideInFromLeft(void *a, int b, int c, Base38 *d, u64 e);
void LoadBackgroundBehindObject(GraphicsEditor *editor);
void ResetGraphicsFrameAnim(GraphicsEditor *editor);
void SetCanvasFrameSprites(GraphicsEditor *editor);
int IsGraphicsEditTargetPart(GraphicsEditor *editor);
void DrawGraphicsEditorBrushPanel_021f33b0(GraphicsEditor *editor);
void FillTilemapRange(void *a, int b);
int IsSceneEnabled(void);
void ResetMenuSoundState(void *a, int b);
void StartScreenFadeOnce(void *a, int b);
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
extern u8 target_020ca010[];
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

    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    ApplyGraphicsSelection(editor);
    FinishGraphicsToolStep_021f4ea4(editor);
    editor->toolStep = 0;
    {
        int v = GetFrameTileDataPtr(editor, editor->subEditItem);
        ReadPackedTileRegion(CURRENT_CANVAS, v);
    }

    if (editor->subEditLarge == 0) {
        int margin = IS_G ? 1 : 2;
        { int q = _s32_div_f(editor->subEditItem, 0xe); gGraphicsColorPage = q + ((s32)((u32)editor->images2524[0].heightTiles >> 1) - margin); }
        gGraphicsEditColor = (s16)REM(editor->subEditItem, 0xe);
        editor->optionPage = editor->savedOptionPage;
        SelectNodeEntry(&editor->colorGroup, editor->optionPage == gGraphicsColorPage ? gGraphicsEditColor : -1);
        RenderColorButtonIcons(editor);
    } else {
        editor->stampItemPage = _s32_div_f(editor->subEditItem, 0xb);
        editor->stampItem = (s16)REM(editor->subEditItem, 0xb);
        editor->stampPage = editor->savedStampPage;
        SelectNodeEntry(&editor->stampCategoryGroup, IS_G ? 4 : 3);
        SelectNodeEntry(&editor->pageItemGroup, editor->stampPage == editor->stampItemPage ? editor->stampItem : -1);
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
        SelectNodeEntry(&editor->toolGroup, gGraphicsLastTool);
    else
        SelectNodeEntry(&editor->toolGroup, 6);
    ApplyGraphicsEditorToolMode(editor);
    SetWidgetValueAndAnimate(editor, 0);
    SetPromptTextImmediate(editor, GetMessageString(gMessageBank, editor->subEditLarge + 0xf006b));
    SaveWidgetPositionAndReset(&editor->toolCursors[4]);
    StartSlideInFromLeft(&editor->toolCursors[4], 0x20, 8, static_cast<Base38 *>((Obj38 *)editor), *(u64 *)gNoCallback);
    editor->toolCursors[4].active = 0;
    LoadBackgroundBehindObject(editor);
    ResetGraphicsFrameAnim(editor);
    GRAPHICS_SET_ACTIVE(&editor->buttons[25], 1);
    editor->toolPanel[1].active = 0;
    SetCanvasFrameSprites(editor);
    if (IsGraphicsEditTargetPart(editor) == 0)
        DrawGraphicsEditorBrushPanel_021f33b0(editor);
    else
        FillTilemapRange(gMainBg1, 0);
    *(s32 *)(gScreens + SUB_SCREEN_WORD_70) = gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT ? 3 : 1;

    if (editor->subEditLarge == 0 && IsSceneEnabled()) {
        if (editor->toolGroup.selected == 5) {
            ResetMenuSoundState(target_020ca010, 0x10);
            StartScreenFadeOnce(target_020ca010, editor->flag1CDC4 ? 0x14b : 0x165);
        } else {
            ResetMenuSoundState(target_020ca010, 0x10);
            StartScreenFadeOnce(target_020ca010, editor->flag1CDC4 ? 0x10f : 0x164);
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
