/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapCanvasUndoBuffer ov017_021eeb70_usa_SwitchGraphicsSelectionSlot
#define AnimatePromptTextFromTable target_02037cf8
#define gGraphicsEditTarget target_021a2c94
#define CopyCanvasLayerBuffer target_02012c1c
#define QueueTileLayerUpload target_020168f8
#define PlaySoundEffect target_02005ba4
#define gPaintScreenCallbacks target_02202600
/* NAMES END */

#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* Entry 124 of the callback table: ResetAnimationAndClearSceneFlag_021eec68. */
#define CALLBACK_RESET_BUTTON 124

/* ov017_graphics_tool.h declares AnimatePromptTextFromTable with u8 *
 * parameters, hence the casts. */
extern "C" {
extern int gGraphicsEditTarget; /* enum GraphicsEditTarget */
void CopyCanvasLayerBuffer(GraphicsCanvas *, GraphicsCanvas *), QueueTileLayerUpload(GraphicsTileLayer *),
    PlaySoundEffect(GraphicsSound *, int);
}

/* Probably undo and redo: switches canvasBuffer, so every frame shows the
 * surface that SaveCanvasUndoSnapshot kept from before the last action.
 * Shows prompt 1 or 2 by undoDone and sets the button's callbackA4 to
 * ResetAnimationAndClearSceneFlag_021eec68. For an object, copies every
 * frame to the sub engine canvases and refreshes their layers. Plays sound
 * 15 or 16 by undoDone. */
extern "C" void SwapCanvasUndoBuffer(GraphicsEditor *editor,
                                                               GraphicsWidget *control) {
  AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, editor->undoDone ? 1 : 2, 0);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_RESET_BUTTON].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_RESET_BUTTON].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&control->callbackA4 = p;
  }
  editor->canvasBuffer = !editor->canvasBuffer;
  if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT) {
    for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; ++i) {
      CopyCanvasLayerBuffer(&editor->subCanvas[i],
                      &editor->canvas[i][editor->canvasBuffer]);
      QueueTileLayerUpload(&editor->subLayers[i]);
    }
  }
  PlaySoundEffect(&editor->soundEffects, editor->undoDone ? 15 : 16);
}
