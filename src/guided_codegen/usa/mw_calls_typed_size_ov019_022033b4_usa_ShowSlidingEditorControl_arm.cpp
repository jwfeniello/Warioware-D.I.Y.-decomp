/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSlidingEditorControl_022033b4 ov019_022033b4_usa_ShowSlidingEditorControl
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define InvokeWidgetCallback target_0200e814
#define SetControlVisibility target_0200ea20
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void SetControlPositionAndRefresh(u8 *, short, short),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int), InvokeWidgetCallback(u8 *);
}
extern "C" void ShowSlidingEditorControl_022033b4(u8 *editor,
                                                            u8 *control,
                                                            int reverse,
                                                            int horizontal) {
  short y = -(*(int *)(editor + 0x2b85c)) * 8;
  if (horizontal)
    SetControlPositionAndRefresh(control, (short)(reverse ? -256 : 256), y);
  else
    SetControlPositionAndRefresh(control, -12, (short)(reverse ? y + 192 : y - 192));
  MoveWidgetToAbsolutePositionAlt(control, -12, y, 8, 4);
  {
    MemberCallbackRecord p = {target_0220b5e0[104].functionAddress,
                              target_0220b5e0[104].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[101].functionAddress,
                              target_0220b5e0[101].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
  SetControlVisibility(control, 1);
  InvokeWidgetCallback(control);
}
