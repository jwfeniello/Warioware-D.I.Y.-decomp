
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_022011e0(u8 *, int), target_02005bbc(u8 *, int);
}
extern "C" void ov019_021f03ec_usa_PositionEditorControl(u8 *editor,
                                                         u8 *control) {
  {
    MemberCallbackRecord p = {target_0220b5e0[79].functionAddress,
                              target_0220b5e0[79].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x74) = p;
  }
  target_022011e0(editor, !(((unsigned)editor[0x1f448] << 28) >> 31));
  target_02005bbc(editor + 0x29e0, 47);
}
