/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGraphicsSelectionPanel ov017_021ec10c_usa_ResetGraphicsSelectionPanel
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */

#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
void SetAnimationActive(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int),
    SetControlVisibility(u8 *, int), RestartControlAnimation(u8 *, int);
}
extern "C" void ResetGraphicsSelectionPanel(u8 *editor,
                                                               u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  SetAnimationActive(editor + 0xc84, 0);
  MoveWidgetToAbsolutePositionAlt(editor + 0x18020, 22, 192, 8, 4);
  MoveWidgetToAbsolutePositionAlt(editor + 0x19cc8, 0, 0, 8, 4);
  for (int i = 0; i <= 32; ++i)
    SetControlVisibility(editor + 0x14af0 + i * 0x170, 0);
  {
    MemberCallbackRecord p = {target_02202600[38].functionAddress,
                              target_02202600[38].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x17acc) = p;
  }
  {
    MemberCallbackRecord p = {target_02202600[37].functionAddress,
                              target_02202600[37].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x17c3c) = p;
  }
  SetAnimationActive(editor + 0x17bd0, 0);
  editor[0x58] |= 0x80;
  RestartControlAnimation(editor + 0x38, 1);
  {
    MemberCallbackRecord p = {target_02202600[36].functionAddress,
                              target_02202600[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec) = p;
  }
}
