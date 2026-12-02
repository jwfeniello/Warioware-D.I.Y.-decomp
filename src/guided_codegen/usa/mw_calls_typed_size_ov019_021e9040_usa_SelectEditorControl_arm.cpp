
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
int target_02206510(u8 *, int, int, int);
void target_0200f144(u8 *, u8 *, int, int), target_02005ba4(u8 *, int),
    target_02039d3c(u8 *);
}
extern "C" void ov019_021e9040_usa_SelectEditorControl(u8 *editor,
                                                       u8 *control) {
  if (target_02206510(editor, *(int *)(editor + 0x2b768),
                      *(int *)(editor + 0x2b76c), *(int *)(editor + 0x2b808)))
    return;
  *(int *)(editor + 0x2b81c) = control[0xbc];
  target_0200f144(editor + 0x207d8, control, 8, 4);
  *(int *)(editor + 0xf37c) = 0;
  target_0200ea20(editor + 0xf370, 0);
  MemberCallbackRecord p = {target_0220b5e0[96].functionAddress,
                            target_0220b5e0[96].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + 0xf3cc) = p;
  target_02005ba4(editor + 0x29d8, 14);
  target_02039d3c(editor);
}
