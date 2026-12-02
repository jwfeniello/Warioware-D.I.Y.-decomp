
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
void target_0200ee2c(u8 *, int), target_0200f084(u8 *, short, short, int, int),
    target_0200ea20(u8 *, int), target_0200f274(u8 *, int);
}
extern "C" void ov017_021ec10c_usa_ResetGraphicsSelectionPanel(u8 *editor,
                                                               u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_0200ee2c(editor + 0xc84, 0);
  target_0200f084(editor + 0x18020, 22, 192, 8, 4);
  target_0200f084(editor + 0x19cc8, 0, 0, 8, 4);
  for (int i = 0; i <= 32; ++i)
    target_0200ea20(editor + 0x14af0 + i * 0x170, 0);
  {
    MemberCallbackRecord p = {target_02202600[38].functionAddress,
                              target_02202600[38].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x17acc) = p;
  }
  {
    MemberCallbackRecord p = {target_02202600[37].functionAddress,
                              target_02202600[37].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x17c3c) = p;
  }
  target_0200ee2c(editor + 0x17bd0, 0);
  editor[0x58] |= 0x80;
  target_0200f274(editor + 0x38, 1);
  {
    MemberCallbackRecord p = {target_02202600[36].functionAddress,
                              target_02202600[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec) = p;
  }
}
