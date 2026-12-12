/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateGraphicsEditorControls ov017_021fab40_usa_ActivateGraphicsEditorControls
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ActivateGraphicsEditorControls(u8 *self,
                                                                  u8 *item) {
  ActivateButtonAndPlaySound(self, item, 0, 1, 0);
  SetAnimationCallback(self + 0xc84, 0, target_020bfc00);
  self[0x58] |= 128;
  RestartControlAnimation(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[54].functionAddress,
                              target_02205524[54].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
  *(MemberCallbackRecord *)(self + 0x8e3c) = target_020bfc00;
  StopSoundHandle_02005be0(self + 0x2670, 0);
}
