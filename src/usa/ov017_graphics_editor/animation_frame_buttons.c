typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/ov017_graphics_editor.h"

void CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *);
void QueueTileLayerUpload(GraphicsTileLayer *);
s32 GetObjectArtFrameCount(u8 *, s32, s32); /* frame count of an animation */
void ShowButtonStateAndPlaySound(GraphicsEditor *, void *, s32, s32, s32);
void ShowTimedButtonHint(GraphicsEditor *, void *, u32, s32);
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
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    ShowTimedButtonHint(editor, button, 0U, 0);
    CommitCanvasRectFill(editor);
    CopyCanvasLayerBuffer(&editor->subCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    QueueTileLayerUpload(&editor->subLayers[gGraphicsEditFrame]);
    editor->canvasChanged = 1;
    gGraphicsEditFrame -= 1;
    WrapValueToRange(&gGraphicsEditFrame, 0, GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) - 1);
    UpdateFrameIndicator(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    RenderPreviousFrameOnionSkin(editor);
}

/* The same one frame forward. */
void SelectNextAnimationFrameButton(GraphicsEditor *editor, void *button) {
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    ShowTimedButtonHint(editor, button, 0U, 0);
    CommitCanvasRectFill(editor);
    CopyCanvasLayerBuffer(&editor->subCanvas[gGraphicsEditFrame], &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    QueueTileLayerUpload(&editor->subLayers[gGraphicsEditFrame]);
    editor->canvasChanged = 1;
    gGraphicsEditFrame += 1;
    WrapValueToRange(&gGraphicsEditFrame, 0, GetObjectArtFrameCount(gSaveManagerHigh.game, gGraphicsEditObject, gGraphicsEditAnimation) - 1);
    UpdateFrameIndicator(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    RenderPreviousFrameOnionSkin(editor);
}
