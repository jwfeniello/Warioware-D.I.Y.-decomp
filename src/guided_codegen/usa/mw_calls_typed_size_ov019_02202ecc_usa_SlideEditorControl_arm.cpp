
#include "src/guided_codegen/usa/ov019_editor_panel.h"
struct Display {
  u8 pad[0xb4];
  int scroll;
};
extern "C" {
extern Display target_020c94f4;
void target_0200ef44(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int);
}
extern "C" void ov019_02202ecc_usa_SlideEditorControl(u8 *editor, u8 *control) {
  short x = -target_020c94f4.scroll;
  short y = -(*(int *)(editor + 0x2b85c)) * 8;
  target_0200ef44(control, x, y);
  target_0200f084(control, (short)(x - 256), y, 7, 2);
  {
    MemberCallbackRecord p = {target_0220b5e0[57].functionAddress,
                              target_0220b5e0[57].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[56].functionAddress,
                              target_0220b5e0[56].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
}
