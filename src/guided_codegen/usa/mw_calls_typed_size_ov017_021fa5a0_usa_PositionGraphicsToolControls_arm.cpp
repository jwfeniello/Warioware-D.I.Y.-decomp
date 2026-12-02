#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ov017_021fa5a0_usa_PositionGraphicsToolControls(u8 *self,
                                                                u8 *item) {
  target_02037bd4(self, item, 0, 1, 0);
  target_0200ee5c(self + 0xc84, 0, target_020bfc00);
  target_0200ee5c(self + 0x9ec8, 0, target_020bfc00);
  target_0200ee5c(self + 0xa280, 0, target_020bfc00);
  target_0200f084(self + 0xa918, 72, 0, 8, 4);
  self[0x58] |= 128;
  target_0200f274(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[1].functionAddress,
                              target_02205524[1].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
}
