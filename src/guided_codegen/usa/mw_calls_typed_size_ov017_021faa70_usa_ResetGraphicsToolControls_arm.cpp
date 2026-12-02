#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ov017_021faa70_usa_ResetGraphicsToolControls(u8 *self,
                                                             u8 *item) {
  target_02037bd4(self, item, 0, 1, 0);
  target_0200f084(self + 0xa918, 72, 0, 8, 4);
  target_0200ee5c(self + 0xc84, 0, target_020bfc00);
  target_0200ee2c(self + 0x3440, 0);
  self[0x58] |= 128;
  target_0200f274(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[55].functionAddress,
                              target_02205524[55].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
  *(MemberCallbackRecord *)(self + 0x8e3c) = target_020bfc00;
  target_02005be0(self + 0x2670, 0);
}
