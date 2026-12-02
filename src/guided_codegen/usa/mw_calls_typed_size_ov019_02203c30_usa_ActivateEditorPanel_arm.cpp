#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_021f7a04(u8 *);
void target_021f920c(u8 *);
}
extern "C" void ov019_02203c30_usa_ActivateEditorPanel(u8 *editor) {
  target_02034430(editor + 0x5ed08, 0);
  target_0200ea20(editor + 0xf370, 1);
  target_0200ea20(editor + 0xf7e8, 0);
  target_0200ea20(editor + 0xfe28, 0);
  target_0200ea20(editor + 0x10fe8, 0);
  target_0200ea20(editor + 0x117f0, 0);
  target_021f7a04(editor);
  target_021f920c(editor);
  target_02204164(editor, target_020bfc00);
  {
    MemberCallbackRecord p = {target_0220b5e0[86].functionAddress,
                              target_0220b5e0[86].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xec5c) = p;
  }
  target_0200ea20(editor + 0xec00, 1);
}
