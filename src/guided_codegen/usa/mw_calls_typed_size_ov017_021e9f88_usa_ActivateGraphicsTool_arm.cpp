/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsTool_021e9f88 ov017_021e9f88_usa_ActivateGraphicsTool
#define AllocCanvasFillBuffer target_020162e4
#define gGraphicsEditFrame target_021a2c88
#define GetCanvasClearColor target_021f5de8
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
#define ActivateButtonAndPlaySound target_02037bd4
#define IsGraphicsEditLocked target_021f5f7c
#define ApplyGraphicsSelection target_021f1dd4
#define SaveCanvasUndoSnapshot target_021f1a80
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares the tool helpers with u8 * parameters,
 * hence the casts at their calls. */
extern "C" {
extern int gGraphicsEditFrame; /* frame being edited */
int GetCanvasClearColor(GraphicsEditor *); /* the blank colour of the canvas */
void AllocCanvasFillBuffer(GraphicsCanvas *, int);
}

/* Entry 5 of the callback table at 02202600: ApplyCanvasToolStep_BurstParticle. */
#define CALLBACK_EFFECT_STEP 5

/* Press handler of an animated canvas clear: like FillGraphicsEditorLayer
 * up to the undo snapshot (sound 10), then allocates the effect buffer of the current frame with the blank colour
 * (AllocCanvasFillBuffer) and makes ApplyCanvasToolStep_BurstParticle the
 * scene's per-frame callback. */
extern "C" void ActivateGraphicsTool_021e9f88(GraphicsEditor *editor,
                                                        GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  IsIdle(10, *(u8 **)context);
  ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  SaveCanvasUndoSnapshot((u8 *)editor);
  AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 0, 1000);
  editor->effectRunning = 1;
  int blank = GetCanvasClearColor(editor);
  AllocCanvasFillBuffer(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer],
                  blank);
  {
    MemberCallbackRecord p = {target_02202600[CALLBACK_EFFECT_STEP].functionAddress,
                              target_02202600[CALLBACK_EFFECT_STEP].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->updateCallback = p;
  }
}
