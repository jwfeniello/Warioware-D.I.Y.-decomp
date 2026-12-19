/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsTool_021e9e80 ov017_021e9e80_usa_ActivateGraphicsTool
#define InitCanvasDisplacementField target_02015bb4
#define gGraphicsEditFrame target_021a2c88
#define GetCanvasClearColor target_021f5de8
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define gPaintScreenCallbacks target_02202600
#define NNS_SndHeapLoadState target_0208dd2c
#define NNS_SndArcLoadGroup target_0208dea0
#define ShowButtonStateAndPlaySound target_02037bd4
#define IsGraphicsEditLocked target_021f5f7c
#define ApplyGraphicsSelection target_021f1dd4
#define SaveCanvasUndoSnapshot target_021f1a80
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
void InitCanvasDisplacementField(GraphicsCanvas *, int);
}

/* Entry 15 of the callback table at 02202600: ApplyCanvasToolStep_FreeBuffer. */
#define CALLBACK_EFFECT_STEP 15

/* Press handler of an animated canvas clear: like FillGraphicsEditorLayer
 * up to the undo snapshot (sound 9), then sets up a displacement field on the current frame with the blank colour
 * (InitCanvasDisplacementField) and makes ApplyCanvasToolStep_FreeBuffer the
 * scene's per-frame callback. */
extern "C" void ActivateGraphicsTool_021e9e80(GraphicsEditor *editor,
                                                        GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  NNS_SndArcLoadGroup(9, *(u8 **)context);
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  SaveCanvasUndoSnapshot((u8 *)editor);
  AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 0, 1000);
  editor->effectRunning = 1;
  int blank = GetCanvasClearColor(editor);
  InitCanvasDisplacementField(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                  blank);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_EFFECT_STEP].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->updateCallback = p;
  }
}
