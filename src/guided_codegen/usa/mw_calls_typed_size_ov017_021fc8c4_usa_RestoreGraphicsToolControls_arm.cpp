/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreGraphicsToolControls ov017_021fc8c4_usa_RestoreGraphicsToolControls
#define SetAnimationCallback target_0200ee5c
#define SetGraphicsToolEnabled target_021fefa4
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void RestoreGraphicsToolControls(u8 *self) {
  SetGraphicsToolEnabled(self, 1);
  SetAnimationCallback(self + 0x9ec8, 0, target_020bfc00);
  SetAnimationCallback(self + 0xa280, 0, target_020bfc00);
  ShowControlWithParams(self + 0xf7d8, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[59].functionAddress,
                              target_02205524[59].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xf88c) = p;
  }
  ResetMenuSoundState(target_020ca010, 16);
}
