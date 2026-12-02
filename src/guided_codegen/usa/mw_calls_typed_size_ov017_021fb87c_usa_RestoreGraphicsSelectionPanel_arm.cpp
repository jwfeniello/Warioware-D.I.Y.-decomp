#include "src/guided_codegen/usa/ov017_graphics_controls.h"
extern "C" {
void target_0203b2b8(u8 *, int), target_0203b330(u8 *),
    target_0203b350(u8 *, int), target_0200e4a4(u8 *),
    target_021fd698(u8 *, int);
int target_02031018(int, int, int);
}
extern "C" void ov017_021fb87c_usa_RestoreGraphicsSelectionPanel(u8 *self) {
  self[0x58] &= ~128;
  target_0203b2b8(self + 0xfbd8, 0);
  target_0203b330(self + 0xfbd8);
  target_021fb984(self + 0xfbd8, 2);
  target_0200e4a4(self + 0x1a808);
  target_0200e4a4(self + 0x1a978);
  target_0200ee2c(self + 0x1a808, 1);
  target_0200ee2c(self + 0x1a978, 1);
  target_0203b350(self + 0xfbd8,
                  target_02031018(target_021cad24.cursor, target_021a2ba4,
                                  *(int *)(self + 0xfbd0)));
  {
    MemberCallbackRecord p = {target_02205524[94].functionAddress,
                              target_02205524[94].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b208) = p;
  }
  {
    MemberCallbackRecord p = {target_02205524[44].functionAddress,
                              target_02205524[44].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(self + 0x1b210) = p;
  }
  target_021fd698(self, 0);
}
