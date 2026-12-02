#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" {
void target_0203b330(u8 *), target_0203b350(u8 *, int);
int target_02030f94(int, int);
}
extern "C" void ov017_021fc6c0_usa_ActivateGraphicsSelectionPanel(u8 *self,
                                                                  u8 *item) {
  target_02037bd4(self, item, 0, 1, 0);
  target_0203b330(self + 0xfbd8);
  target_0203b350(self + 0xfbd8,
                  target_02030f94(target_021cad24.cursor, target_021a2c64));
  target_0200ee2c(self + 0x1a978, 1);
  target_0200f274(self + 0x38, 8);
  {
    MemberCallbackRecord p = {target_02205524[29].functionAddress,
                              target_02205524[29].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xec) = p;
  }
  self[0x58] |= 128;
  target_0200ee2c(self + 0x88b8, 0);
  target_0200ee5c(self + 0xc84, 0, target_020bfc00);
  target_021fefa4(self, 1);
}
