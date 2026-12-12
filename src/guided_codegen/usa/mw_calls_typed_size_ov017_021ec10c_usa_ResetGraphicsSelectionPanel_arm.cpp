/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFramePickerFrames ov017_021ec10c_usa_ResetGraphicsSelectionPanel
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
#include "wwdiy/graphics_editor.h"

/* ov017_graphics_tool.h declares ActivateButtonAndPlaySound with u8 *
 * parameters, hence the casts. */
extern "C" {
void SetAnimationActive(void *, int), MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, short, short, int, int),
    SetControlVisibility(GraphicsWidget *, int), RestartControlAnimation(void *, int);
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
  ActivateButtonAndPlaySound((u8 *)editor, (u8 *)control, 0, 1, 0);
  SetAnimationActive(editor->controlC84, 0);
  MoveWidgetToAbsolutePositionAlt(&editor->pickerAnimationPanel, 22, 192, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&editor->pickerFramePanel, 0, 0, 8, 4);
  for (int i = 0; i <= PICKER_CURSOR; ++i)
    SetControlVisibility(&editor->pickerWidgets[i], 0);
  {
    MemberCallbackRecord p = {target_02202600[38].functionAddress,
                              target_02202600[38].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_OK_BUTTON].pressCallback = p;
  }
  {
    MemberCallbackRecord p = {target_02202600[37].functionAddress,
                              target_02202600[37].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->pickerWidgets[PICKER_BACK_BUTTON].pressCallback = p;
  }
  SetAnimationActive(&editor->pickerWidgets[PICKER_BACK_BUTTON], 0);
  editor->controlFlags |= GRAPHICS_SCENE_BUSY;
  RestartControlAnimation(&editor->vtable38, 1);
  {
    MemberCallbackRecord p = {target_02202600[36].functionAddress,
                              target_02202600[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&editor->animationEndCallback = p;
  }
}
