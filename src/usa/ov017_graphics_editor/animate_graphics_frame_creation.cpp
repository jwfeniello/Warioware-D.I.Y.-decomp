typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save_access.h"

/* The timer a step is run with (20.12 frames). */
struct StepTimer {
  int pad0[3];
  int elapsed;
};

extern "C" {
extern u8 gMainBg1[];
extern int gGraphicsEditObject, gGraphicsEditFrame, gGraphicsEditAnimation, gGraphicsEditTarget;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int);
u8 *GetGraphicsEditTargetData(GraphicsEditor *, int, int);
void PlaySoundEffect(GraphicsSound *, int), CopyTilemap(u8 *, int, int, GraphicsImageC *),
    DrawTwoRowNumber(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *),
    UploadTileLayer(GraphicsTileLayer *), ReadPackedTileRegion(GraphicsCanvas *, u8 *),
    AppendAnimationFrame(u8 *, int, int), ResetGraphicsCanvasForAssetType(GraphicsEditor *, int, u8 *),
    UpdateFrameIndicator(GraphicsEditor *), UpdateFrameAddDeleteButtons(GraphicsEditor *),
    UpdateFrameAnimationControls(GraphicsEditor *),
    UpdateFrameOverlayButton(GraphicsEditor *),
    UpdateGraphicsMenuObjects(GraphicsEditor *, int), RenderPreviousFrameOnionSkin(GraphicsEditor *),
    ClearEditorUndo(GraphicsEditor *), ResetAnimationTimer(GraphicsEditor *);
}
#define EDITED_GAME gSaveManager.EditedGame()

/* Step while a cel is added: counts its object points down from the free
 * ones, one a frame with a click, and 30 frames after the end adds a copy
 * of the current cel to the animation and selects it. Returns 1 when done. */
extern "C" int AnimateGraphicsFrameCreation(GraphicsEditor *editor, StepTimer *step) {
  int timer = step->elapsed;
  int paid = timer >> 12;
  int have = GetFreeObjectTileCount(EDITED_GAME);
  int cost = GetObjectFrameTileCount(EDITED_GAME, gGraphicsEditObject);
  if (paid <= cost && (paid & 1))
    PlaySoundEffect(&editor->soundEffects, 39);
  u8 *layer = gMainBg1;
  if (paid > cost)
    paid = cost;
  CopyTilemap(layer, 3, 5, &editor->tilemaps[12]);
  DrawTwoRowNumber(layer, 9, 7, have - paid, 3, 15);
  DrawNumber(layer, 17, 7, cost - paid, 3, 15);
  DrawNumber(layer, 25, 7, have - cost, 3, 15);
  if (step->elapsed >= (cost + 30) * 4096) {
    PlaySoundEffect(&editor->soundEffects, 168);
    CopyCanvasLayerBuffer(
        &editor->subCanvas[gGraphicsEditFrame],
        &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    UploadTileLayer(&editor->subLayers[gGraphicsEditFrame]);
    ReadPackedTileRegion(
        &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
        GetGraphicsEditTargetData(editor, gGraphicsEditTarget, gGraphicsEditFrame));
    AppendAnimationFrame(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation);
    gGraphicsEditFrame =
        GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation) - 1;
    ResetGraphicsCanvasForAssetType(editor, gGraphicsEditFrame,
                    GetGraphicsEditTargetData(editor, gGraphicsEditTarget, gGraphicsEditFrame));
    CopyCanvasLayerBuffer(
        &editor->framesWithoutSelection[gGraphicsEditFrame],
        &editor->canvas[gGraphicsEditFrame][editor->canvasBuffer]);
    UpdateFrameIndicator(editor);
    UpdateFrameAddDeleteButtons(editor);
    UpdateFrameAnimationControls(editor);
    UpdateFrameOverlayButton(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    RenderPreviousFrameOnionSkin(editor);
    ClearEditorUndo(editor);
    ResetAnimationTimer(editor);
    return 1;
  }
  return 0;
}
