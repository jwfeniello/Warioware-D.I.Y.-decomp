#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
extern u8 str_Menu_GTG_ov017[], str_GTGEditor_Whirl_B[]; /* resource list and effect table, as passed */
void SetRomDirectory(u8 *), InitCanvasEffectBuffers(GraphicsCanvas *, int, u8 *);
}

/* Entry 59 of the callback table at 02202600: ApplyCanvasToolStep_ResizeBuffer. */
#define CALLBACK_EFFECT_STEP 59

/* Press handler of an animated canvas clear: like FillGraphicsEditorLayer
 * up to the undo snapshot (sound 8), then loads the resources of str_Menu_GTG_ov017, sets up the effect buffers of
 * the current frame with the blank colour (InitCanvasEffectBuffers) and
 * makes ApplyCanvasToolStep_ResizeBuffer the scene's per-frame callback. */
extern "C" void ActivateGraphicsTool_021e9d64(GraphicsEditor *editor,
                                                        GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  NNS_SndArcLoadGroup(8, *(u8 **)context);
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  SaveCanvasUndoSnapshot((u8 *)editor);
  ShowTimedButtonHint((u8 *)editor, (u8 *)control, 0, 1000);
  editor->effectRunning = 1;
  SetRomDirectory(str_Menu_GTG_ov017);
  int blank = GetCanvasClearColor(editor);
  InitCanvasEffectBuffers(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                  blank, str_GTGEditor_Whirl_B);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->updateCallback = p;
  }
}
