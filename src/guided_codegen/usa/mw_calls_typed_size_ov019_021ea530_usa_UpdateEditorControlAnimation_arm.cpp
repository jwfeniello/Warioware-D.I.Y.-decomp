#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
extern u8 target_021a0b20[];
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02008ec0(u8 *, int, int, int, int, int), target_02011910(u8 *),
    target_0200e560(u8 *, short, short);
}
extern "C" void ov019_021ea530_usa_UpdateEditorControlAnimation(u8 *editor) {
  target_0200906c(target_021a0b20, 4, 7, 24, 16,
                  (((*(int *)(editor + 0xf37c) / 4096) >> 2) & 1)
                      ? editor + 0x28e8
                      : editor + 0x28fc,
                  0, 0);
  if (*(int *)(editor + 0xf37c) >= 0x14000) {
    target_02008ec0(target_021a0b20, 4, 7, 24, 16, 0);
    *(int *)(editor + 0x2b840) = 0;
    *(int *)(editor + 0x2b844) = 0;
    target_02011910(editor + 0xf448);
    target_0200e560(editor + 0xf5b8, (short)(*(int *)(editor + 0x2b840) / 4096),
                    (short)(*(int *)(editor + 0x2b844) / 4096));
    target_0200ea20(editor + 0xf370, 1);
    *(int *)(editor + 0xf37c) = 0;
    MemberCallbackRecord p = {target_0220b5e0[196].functionAddress,
                              target_0220b5e0[196].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xf3cc) = p;
    ((EditorControl *)(editor + 0xf370))->setState(0);
    editor[0xf7bc] = 0;
  }
}
