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
extern int gGraphicsEditObject, gGraphicsEditFrame, gGraphicsEditAnimation;
int GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int);
void PlaySoundEffect(GraphicsSound *, int), CopyTilemap(u8 *, int, int, GraphicsImageC *),
    DrawTwoRowNumber(u8 *, int, int, int, int, int),
    DrawNumber(u8 *, int, int, int, int, int), CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *),
    QueueTileLayerUpload(GraphicsTileLayer *), RemoveObjectAnimationFrame(u8 *, int, int, int),
    UpdateFrameIndicator(GraphicsEditor *), UpdateFrameAddDeleteButtons(GraphicsEditor *), UpdateFrameAnimationControls(GraphicsEditor *),
    UpdatePlayButtonIcon(GraphicsEditor *, int),
    UpdateFrameOverlayButton(GraphicsEditor *), UpdateGraphicsMenuObjects(GraphicsEditor *, int), RenderPreviousFrameOnionSkin(GraphicsEditor *),
    ClearEditorUndo(GraphicsEditor *), ResetAnimationTimer(GraphicsEditor *);
}
#define EDITED_GAME gSaveManager.EditedGame()
/* The cast makes the compiler add the array's offset to the editor first. */
#define PLAYER_FRAMES ((GraphicsWidgetList *)editor->playerFrames)

/* Step while a cel is deleted: counts its object points back to the free
 * ones, then moves the cels behind it up, in the editor and in the game,
 * and selects the one that took its place. Returns 1 when done. */
extern "C" int AnimateGraphicsFrameDeletion(GraphicsEditor *editor, StepTimer *step) {
  int timer = step->elapsed;
  int back = timer >> 12;
  int have = GetFreeObjectTileCount(EDITED_GAME);
  int cost = GetObjectFrameTileCount(EDITED_GAME, gGraphicsEditObject);
  if (back <= cost && (back & 1))
    PlaySoundEffect(&editor->soundEffects, 39);
  u8 *layer = gMainBg1;
  if (back > cost)
    back = cost;
  CopyTilemap(layer, 3, 5, &editor->tilemaps[13]);
  DrawTwoRowNumber(layer, 9, 7, have + back, 3, 15);
  DrawNumber(layer, 17, 7, cost - back, 3, 15);
  DrawNumber(layer, 25, 7, have + cost, 3, 15);
  if (step->elapsed >= (cost + 30) * 4096) {
    PlaySoundEffect(&editor->soundEffects, 169);
    int count = GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation);
    if (editor->animationPlaying == 0 && gGraphicsEditFrame != count - 1) {
      for (int i = gGraphicsEditFrame; i < count - 1; i++) {
        int next = i + 1;
        PLAYER_FRAMES[i].originX = PLAYER_FRAMES[next].originX;
        PLAYER_FRAMES[i].originY = PLAYER_FRAMES[next].originY;
      }
    }
    for (int i = gGraphicsEditFrame; i < count - 1; i++) {
      for (int j = 0; j < 2; j++)
        CopyCanvasLayerBuffer(&editor->canvas[i][j], &editor->canvas[i + 1][j]);
      CopyCanvasLayerBuffer(&editor->subCanvas[i], &editor->canvas[i][editor->canvasBuffer]);
      QueueTileLayerUpload(&editor->subLayers[i]);
      CopyCanvasLayerBuffer(&editor->framesWithoutSelection[i], &editor->framesWithoutSelection[i + 1]);
    }
    RemoveObjectAnimationFrame(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame);
    if (gGraphicsEditFrame == count - 1)
      gGraphicsEditFrame--;
    if (GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation) == 1 &&
        editor->onionSkinShown)
      editor->onionSkinShown = 0;
    RenderPreviousFrameOnionSkin(editor);
    UpdateFrameIndicator(editor);
    UpdateFrameAddDeleteButtons(editor);
    UpdatePlayButtonIcon(editor, 1);
    UpdateFrameAnimationControls(editor);
    UpdateFrameOverlayButton(editor);
    UpdateGraphicsMenuObjects(editor, 0);
    ClearEditorUndo(editor);
    ResetAnimationTimer(editor);
    return 1;
  }
  return 0;
}
