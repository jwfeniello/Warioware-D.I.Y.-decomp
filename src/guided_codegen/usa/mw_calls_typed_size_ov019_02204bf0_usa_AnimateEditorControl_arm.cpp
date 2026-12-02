#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_0200ef04(u8 *);
void target_0200d814(u8 *);
void target_0200d78c(u8 *, int, int, int, int, int, int);
}
extern "C" void ov019_02204bf0_usa_AnimateEditorControl(u8 *editor) {
  target_0200ea20(editor + 0xecd8, 1);
  target_0200ef04(editor + 0xecd8);
  editor[0xed04] &= ~1;
  target_0200d814(editor + 0xecfc);
  target_0200d78c(editor + 0xecfc, 0, -1, -12, -192, 0, 0);
  target_0200d78c(editor + 0xecfc, 20, -1, -12, -192, 4, 1);
  target_0200d78c(editor + 0xecfc, 28, -1, -12, 0, 0, 1);
  {
    MemberCallbackRecord p = {target_0220b5e0[68].functionAddress,
                              target_0220b5e0[68].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0xed34) = p;
  }
}
