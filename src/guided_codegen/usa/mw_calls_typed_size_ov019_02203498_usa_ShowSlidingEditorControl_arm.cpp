/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSlidingEditorControl_02203498 ov019_02203498_usa_ShowSlidingEditorControl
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
extern "C" void ShowSlidingEditorControl_02203498(u8 *editor,
                                                            u8 *control,
                                                            int reverse,
                                                            int horizontal) {
  if (horizontal)
    SetControlPositionAndRefresh(control, (short)(reverse ? -256 : 256), 0);
  else
    SetControlPositionAndRefresh(control, 0, (short)(reverse ? 0 + 192 : 0 - 192));
  MoveWidgetToAbsolutePositionAlt(control, 0, 0, 8, 4);
  {
    MemberCallbackRecord p = {target_0220b5e0[42].functionAddress,
                              target_0220b5e0[42].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[41].functionAddress,
                              target_0220b5e0[41].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
  SetControlVisibility(control, 1);
  InvokeWidgetCallback(control);
}
