#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_021f9654(u8 *);
void target_021f7abc(u8 *);
}
extern "C" void ov019_02203dd0_usa_ActivateEditorPanel(u8 *editor) {
  target_02034430(editor + 0x5ed08, 0);
  target_0200ea20(editor + 0xf370, 0);
  target_0200ea20(editor + 0xf7e8, 0);
  target_0200ea20(editor + 0xfe28, 1);
  target_0200ea20(editor + 0x10fe8, 0);
  target_0200ea20(editor + 0x117f0, 0);
  target_021f9654(editor);
  target_02204164(editor, target_020bfc00);
  {
    MemberCallbackRecord p = {target_0220b5e0[33].functionAddress,
                              target_0220b5e0[33].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  target_0200ea20(editor + 0xec00, 1);
  target_021f7abc(editor);
}
