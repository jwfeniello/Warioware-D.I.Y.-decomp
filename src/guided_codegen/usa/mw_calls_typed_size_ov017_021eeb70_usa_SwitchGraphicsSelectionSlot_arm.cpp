
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern int target_021a2c94;
void target_02012c1c(u8 *, u8 *), target_020168f8(u8 *),
    target_02005ba4(u8 *, int);
}
extern "C" void ov017_021eeb70_usa_SwitchGraphicsSelectionSlot(u8 *editor,
                                                               u8 *control) {
  target_02037cf8(editor, control, editor[0x1cda4] ? 1 : 2, 0);
  {
    MemberCallbackRecord p = {target_02202600[124].functionAddress,
                              target_02202600[124].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xa4) = p;
  }
  *(int *)(editor + 0x1dd40) = !*(int *)(editor + 0x1dd40);
  if (target_021a2c94 == 1) {
    for (int i = 0; i < 4; ++i) {
      target_02012c1c(editor + 0x1d440 + i * 128,
                      editor + 0x1ce40 + i * 256 +
                          *(int *)(editor + 0x1dd40) * 128);
      target_020168f8(editor + 0x1ce04 + i * 12);
    }
  }
  target_02005ba4(editor + 0x2b64, editor[0x1cda4] ? 15 : 16);
}
