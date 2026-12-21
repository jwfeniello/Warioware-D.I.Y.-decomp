#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
void InitCanvasBurstEffect(GraphicsCanvas *, int);
}

/* Entry 5 of the callback table at 02202600: ApplyCanvasToolStep_BurstParticle. */
#define CALLBACK_EFFECT_STEP 5

/* Press handler of an animated canvas clear: like FillGraphicsEditorLayer
 * up to the undo snapshot (sound 10), then allocates the effect buffer of the current frame with the blank colour
 * (InitCanvasBurstEffect) and makes ApplyCanvasToolStep_BurstParticle the
 * scene's per-frame callback. */
extern "C" void ActivateGraphicsTool_021e9f88(GraphicsEditor *editor,
                                                        GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  NNS_SndArcLoadGroup(10, *(u8 **)context);
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  SaveCanvasUndoSnapshot((u8 *)editor);
  ShowTimedButtonHint((u8 *)editor, (u8 *)control, 0, 1000);
  editor->effectRunning = 1;
  int blank = GetCanvasClearColor(editor);
  InitCanvasBurstEffect(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                  blank);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->updateCallback = p;
  }
}
