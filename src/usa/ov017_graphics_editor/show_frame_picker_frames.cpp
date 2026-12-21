
#include "generated/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares ShowButtonStateAndPlaySound with u8 *
 * parameters, hence the casts. */
extern "C" {
void SetMotionReverse(void *, int), MoveDisplayObjectTo(GraphicsWidgetList *, short, short, int, int),
    SetControlVisibility(GraphicsWidget *, int), StartMotionDelay(void *, int);
}

/* Press handler of picker button [33] while an animation is picked: goes
 * on to picking a frame. Deactivates the control at 0xC84, slides pickerAnimationPanel
 * out to (22, 192) and pickerFramePanel in to (0, 0), hides picker widgets
 * [0]-[32], makes [33] paste the picked frame (PasteSelectedGraphicsFrame,
 * entry 38) and [34] go back (OpenFramePickerButton, entry 37),
 * deactivates [34], sets GRAPHICS_SCENE_BUSY and restarts animation 1 of
 * the scene's control with RenderGraphicsSelectionFrames (entry 36) as its
 * end callback. */
extern "C" void ShowFramePickerFrames(GraphicsEditor *editor,
                                                               GraphicsWidget *control) {
  ShowButtonStateAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SetMotionReverse(editor->controlC84, 0);
  MoveDisplayObjectTo(&editor->pickerAnimationPanel, 22, 192, 8, 4);
  MoveDisplayObjectTo(&editor->pickerFramePanel, 0, 0, 8, 4);
  for (int i = 0; i <= PICKER_CURSOR; ++i)
    SetControlVisibility(&editor->pickerWidgets[i], 0);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[38].functionAddress,
                              gPaintScreenCallbacks[38].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_OK_BUTTON].pressCallback = p;
  }
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[37].functionAddress,
                              gPaintScreenCallbacks[37].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_BACK_BUTTON].pressCallback = p;
  }
  SetMotionReverse(&editor->pickerWidgets[PICKER_BACK_BUTTON], 0);
  editor->controlFlags |= GRAPHICS_SCENE_BUSY;
  StartMotionDelay(&editor->vtable38, 1);
  {
    MemberCallbackRecord p = {gPaintScreenCallbacks[36].functionAddress,
                              gPaintScreenCallbacks[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->animationEndCallback = p;
  }
}
