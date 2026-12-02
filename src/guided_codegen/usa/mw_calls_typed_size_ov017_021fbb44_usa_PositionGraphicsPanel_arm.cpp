#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ov017_021fbb44_usa_PositionGraphicsPanel(u8 *self) {
  target_0200f274(self + 0xfbd8, 8);
  {
    MemberCallbackRecord p = {target_02205524[42].functionAddress,
                              target_02205524[42].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xfc8c) = p;
  }
  target_0200ee2c(self + 0x1a808, 0);
  target_0200ee5c(self + 0xc84, 0, target_020bfc00);
}
