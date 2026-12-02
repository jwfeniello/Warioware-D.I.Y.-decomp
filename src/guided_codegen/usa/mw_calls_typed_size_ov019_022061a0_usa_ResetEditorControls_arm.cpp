#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_021f19e4(u8 *, int);
void target_021f7b18(u8 *, int);
}
extern "C" void ov019_022061a0_usa_ResetEditorControls(u8 *editor) {
  *(int *)(editor + 0x2b75c) = -1;
  *(int *)(editor + 0x10ff4) = 0;
  {
    MemberCallbackRecord p = {target_0220b5e0[59].functionAddress,
                              target_0220b5e0[59].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x11044) = p;
  }
  target_0200ea20(editor + 0x110c0, 0);
  target_0200ea20(editor + 0x11230, 0);
  target_0200ea20(editor + 0x113a0, 0);
  target_0200ea20(editor + 0x11510, 0);
  target_0200ea20(editor + 0x11680, 0);
  target_021f19e4(editor, 0);
  target_021f7b18(editor, 0);
}
