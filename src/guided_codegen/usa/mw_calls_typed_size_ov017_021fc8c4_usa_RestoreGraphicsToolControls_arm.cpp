#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" void ov017_021fc8c4_usa_RestoreGraphicsToolControls(u8 *self) {
  target_021fefa4(self, 1);
  target_0200ee5c(self + 0x9ec8, 0, target_020bfc00);
  target_0200ee5c(self + 0xa280, 0, target_020bfc00);
  target_02012198(self + 0xf7d8, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[59].functionAddress,
                              target_02205524[59].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0xf88c) = p;
  }
  target_02005f8c(target_020ca010, 16);
}
