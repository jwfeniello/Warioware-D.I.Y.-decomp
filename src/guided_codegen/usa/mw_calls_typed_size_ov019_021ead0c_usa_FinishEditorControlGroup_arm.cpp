
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_021f19e4(u8 *, int);
extern const u8 target_02208a0c[];
extern const unsigned short target_022089f0[];
}
extern "C" void ov019_021ead0c_usa_FinishEditorControlGroup(u8 *editor,
                                                            u8 *control) {
  int index = *(int *)(editor + 0x2b75c);
  target_021f19e4(editor,
                  (*(int *)(control + 12) / 4096 - target_02208a0c[index]) / 2);
  if (*(int *)(control + 12) >=
      (target_022089f0[*(int *)(editor + 0x2b75c)] << 12)) {
    *(int *)(editor + 0x10ff4) = 0;
    MemberCallbackRecord p = {target_0220b5e0[183].functionAddress,
                              target_0220b5e0[183].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x11044) = p;
    target_0200ea20(editor + 0x110c0, 0);
    target_0200ea20(editor + 0x11230, 0);
    target_0200ea20(editor + 0x113a0, 0);
    target_0200ea20(editor + 0x11510, 0);
    target_0200ea20(editor + 0x11680, 0);
    target_021f19e4(editor, 0);
  }
}
