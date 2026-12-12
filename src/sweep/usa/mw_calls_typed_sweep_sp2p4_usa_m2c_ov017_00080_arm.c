/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPrevAnimationFrameButton ov017_021eb478_usa_m2c_sweep_sp2p4_byte
#define SelectNextAnimationFrameButton ov017_021eb574_usa_m2c_sweep_sp2p4_byte
#define gGraphicsEditFrame target_021a2c88
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
#define GetObjectArtFrameCount target_02031458
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define WrapValueToRange target_021e98b0
#define CommitCanvasRectFill target_021f1d0c
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsMenuObjects target_021f3ae8
#define gSaveManagerHigh target_021cad24
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *);
void GetSpriteTileOffsetForEngine(GraphicsTileLayer *);
s32 GetObjectArtFrameCount(u8 *, s32, s32); /* frame count of an animation */
void ActivateButtonAndPlaySound(GraphicsEditor *, void *, s32, s32, s32);
void AnimatePromptTextFromTable(GraphicsEditor *, void *, u32, s32);
void WrapValueToRange(s32 *, s32, s32);
void CommitCanvasRectFill(GraphicsEditor *);
void RenderPreviousFrameOnionSkin(GraphicsEditor *);
void UpdateFrameIndicator(GraphicsEditor *);
void UpdateGraphicsMenuObjects(GraphicsEditor *, s32);
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsEditObject; /* object being edited */
extern s32 gGraphicsEditFrame; /* frame being edited */
extern s32 gGraphicsEditAnimation; /* animation being edited */

/* Frame step buttons. Each copies the frame being drawn into its sub
 * engine canvas (subCanvas[frame]) and refreshes that frame's tile layer, marks
 * the canvas changed, steps the frame with wrap-around over the animation's
 * frame count, then redraws the frame indicator, the menu objects and the
 * onion skin of the previous frame. */

void SelectPrevAnimationFrameButton(GraphicsEditor *editor, void *button) {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    AnimatePromptTextFromTable(editor, button, 0U, 0);
    CommitCanvasRectFill(editor);
    CopyCanvasLayerBuffer(&editor->subCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    GetSpriteTileOffsetForEngine(&editor->subLayers[gGraphicsEditFrame]);
    editor->canvasChanged = 1;
    gGraphicsEditFrame -= 1;
    WrapValueToRange(&gGraphicsEditFrame, 0, GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) - 1);
    UpdateFrameIndicator(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    RenderPreviousFrameOnionSkin(editor);
}

/* The same one frame forward. */
void SelectNextAnimationFrameButton(GraphicsEditor *editor, void *button) {
    ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
    AnimatePromptTextFromTable(editor, button, 0U, 0);
    CommitCanvasRectFill(editor);
    CopyCanvasLayerBuffer(&editor->subCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    GetSpriteTileOffsetForEngine(&editor->subLayers[gGraphicsEditFrame]);
    editor->canvasChanged = 1;
    gGraphicsEditFrame += 1;
    WrapValueToRange(&gGraphicsEditFrame, 0, GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) - 1);
    UpdateFrameIndicator(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    RenderPreviousFrameOnionSkin(editor);
}
