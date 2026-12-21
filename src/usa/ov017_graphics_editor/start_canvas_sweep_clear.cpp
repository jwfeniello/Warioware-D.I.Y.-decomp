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
  ShowTimedButtonHint((u8 *)editor, (u8 *)control, 0, 1000);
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
