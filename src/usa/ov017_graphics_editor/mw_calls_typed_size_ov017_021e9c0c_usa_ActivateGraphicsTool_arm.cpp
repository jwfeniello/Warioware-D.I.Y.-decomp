/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCanvasSweepClear ov017_021e9c0c_usa_ActivateGraphicsTool
#define gPaintScreenCallbacks target_02202600
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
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
void SetControlVisibility(GraphicsWidget *, int), SetSpriteAnimationIndex(unsigned char *, int);
}

/* Entries of the callback table at 02202600 used here. */
#define CALLBACK_SWEEP_ROW 14       /* UpdateEditorHorizontalGuide */
#define CALLBACK_SWEEP_MOVE 7       /* ScrollGraphicsEditorCursor */

/* Press handler of the sweeping canvas clear: like FillGraphicsEditorLayer
 * up to the undo snapshot (sound 7), then starts the sweep instead of
 * filling at once. The scene's per-frame callback becomes
 * UpdateEditorHorizontalGuide, sweepWidgets[0] shows sprite 105, and
 * sweepWidgets[1] starts at (128, 192) with ScrollGraphicsEditorCursor as
 * its per-frame callback, run on the scene's control at 0x38. */
extern "C" void StartCanvasSweepClear(GraphicsEditor *editor,
                                                        GraphicsWidget *control) {
  if (FinishGraphicsToolStep_021f4ea4((u8 *)editor))
    return;
  u8 *context = (u8 *)&target_0219f040;
  NNS_SndHeapLoadState(*(u8 **)context, 2);
  NNS_SndArcLoadGroup(7, *(u8 **)context);
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  if (IsGraphicsEditLocked((u8 *)editor))
    return;
  ApplyGraphicsSelection((u8 *)editor);
  FinishGraphicsToolStep_021f4ea4((u8 *)editor);
  editor->toolStep = 0;
  SaveCanvasUndoSnapshot((u8 *)editor);
  AnimatePromptTextFromTable((u8 *)editor, (u8 *)control, 0, 1000);
  editor->effectRunning = 1;
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_SWEEP_ROW].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_SWEEP_ROW].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->updateCallback = p;
  }
  SetControlVisibility(&editor->sweepWidgets[0], 1);
  SetSpriteAnimationIndex(editor->sweepWidgets[0].image, 105);
  editor->sweepWidgets[1].x = 128;
  editor->sweepWidgets[1].y = 192;
  SetControlVisibility(&editor->sweepWidgets[1], 1);
  /* &editor->vtable38 with the null check of a base class conversion. */
  u8 *owner = (u8 *)editor;
  if (owner)
    owner += 56;
  editor->sweepWidgets[1].receiver = owner;
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[CALLBACK_SWEEP_MOVE].functionAddress,
                              gPaintScreenCallbacks[CALLBACK_SWEEP_MOVE].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->sweepWidgets[1].updateCallback = p;
  }
  SetSpriteAnimationIndex(editor->sweepWidgets[1].image, 105);
}
