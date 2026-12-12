/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSelectedGraphicsTool ov017_021f9178_usa_ActivateSelectedGraphicsTool
#define SetAnimationCallback target_0200ee5c
#define ActivateButtonAndPlaySound target_02037bd4
#define IsGraphicsToolUnlocked target_021ff7f0
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ActivateSelectedGraphicsTool(u8 *self,
                                                                u8 *item) {
  target_021a2ba0 = *(int *)(self + 0xfbd0);
  ActivateButtonAndPlaySound(self, item,
                  IsGraphicsToolUnlocked(self, target_021a2c64, target_021a2ba0), 1,
                  0);
  SetAnimationCallback(self + 0x9ec8, 0, target_020bfc00);
  SetAnimationCallback(self + 0xa280, 0, target_020bfc00);
  ShowControlWithParams(self + 0xf7d8, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[82].functionAddress,
                              target_02205524[82].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xf88c) = p;
  }
}
