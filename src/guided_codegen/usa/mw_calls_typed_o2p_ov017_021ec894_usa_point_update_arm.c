/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToFramePickerAnimations ov017_021ec894_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define SetControlVisibility target_0200ea20_a2
#define SetAnimationActive target_0200ee2c_a2
#define RestartControlAnimation target_0200f274_a2
#define ActivateButtonAndPlaySound target_02037bd4_a5
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Entry 70 of the callback table: OpenEditorGridPanel_021ec020. */
#define CALLBACK_OPEN_GRID_PANEL 70

extern GraphicsCallback target_02202600[]; /* the callback table */
extern void SetControlVisibility(GraphicsWidget *, s32);
extern void SetAnimationActive(void *, s32);
extern void MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, s16, s32, u16, u8);
extern void RestartControlAnimation(void *, u16);
extern void ActivateButtonAndPlaySound(GraphicsEditor *, GraphicsWidget *, u8, s32, s32);

/* Press handler of picker button [34] while a frame is picked: goes back
 * to picking an animation. Deactivates the control at 0xC84, sets
 * GRAPHICS_SCENE_BUSY, slides pickerAnimationPanel back to (0, 0) and pickerFramePanel out to
 * (-22, -192), hides the cursor and restarts animation 8 of the scene's
 * control with OpenEditorGridPanel_021ec020 as its end callback. */
void ReturnToFramePickerAnimations(GraphicsEditor *editor, GraphicsWidget *button)
{
  ActivateButtonAndPlaySound(editor, button, 1, 1, 0);
  SetAnimationActive(editor->controlC84, 0);
  editor->controlFlags |= GRAPHICS_SCENE_BUSY;
  MoveWidgetToAbsolutePositionAlt(&editor->pickerAnimationPanel, 0, 0, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&editor->pickerFramePanel, -22, -192, 8, 4);
  SetControlVisibility(&editor->pickerWidgets[PICKER_CURSOR], 0);
  RestartControlAnimation(&editor->vtable38, 8);
  {
      GraphicsCallback callback = target_02202600[CALLBACK_OPEN_GRID_PANEL];
      callback.thisAdjust -= 0x70;
      editor->animationEndCallback = callback;
  }
}
