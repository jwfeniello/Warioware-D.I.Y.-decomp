#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_01ff82f0(u8 *, int, int);
void target_01ff8398(u8 *, int);
void target_01ff87cc(u8 *, int, int);
void target_021f19e4(u8 *, int);
void target_021f7b18(u8 *, int);
void target_021f9724(u8 *);
}
extern "C" void ov019_02203ea0_usa_ActivateEditorPanel(u8 *editor) {
  target_02034430(editor + 0x5ed08, 0);
  target_0200ea20(editor + 0xf370, 0);
  target_0200ea20(editor + 0xf7e8, 0);
  target_0200ea20(editor + 0xfe28, 0);
  target_0200ea20(editor + 0x10fe8, 1);
  target_0200ea20(editor + 0x117f0, 0);
  target_02204164(editor, target_020bfc00);
  {
    MemberCallbackRecord p = {target_0220b5e0[32].functionAddress,
                              target_0220b5e0[32].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  target_0200ea20(editor + 0xec00, 1);
  target_01ff82f0(editor + 0x25c8, 24, 16);
  target_01ff8398(editor + 0x25c8, 1);
  target_01ff87cc(editor + 0x25c8, 39, 32);
  target_021f19e4(editor, 0);
  target_021f7b18(editor, 1);
  *(int *)(editor + 0x2b75c) = -1;
  target_021f9724(editor);
}
