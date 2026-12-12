/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetGraphicsToolControls ov017_021faa70_usa_ResetGraphicsToolControls
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetAnimationCallback target_0200ee5c
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ResetGraphicsToolControls(u8 *self,
                                                             u8 *item) {
  ActivateButtonAndPlaySound(self, item, 0, 1, 0);
  MoveWidgetToAbsolutePositionAlt(self + 0xa918, 72, 0, 8, 4);
  SetAnimationCallback(self + 0xc84, 0, target_020bfc00);
  SetAnimationActive(self + 0x3440, 0);
  self[0x58] |= 128;
  RestartControlAnimation(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[55].functionAddress,
                              target_02205524[55].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
  *(MemberCallbackRecord *)(self + 0x8e3c) = target_020bfc00;
  StopSoundHandle_02005be0(self + 0x2670, 0);
}
