
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_0200ef44(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int), target_0200e814(u8 *);
}
extern "C" void ov019_022033b4_usa_ShowSlidingEditorControl(u8 *editor,
                                                            u8 *control,
                                                            int reverse,
                                                            int horizontal) {
  short y = -(*(int *)(editor + 0x2b85c)) * 8;
  if (horizontal)
    target_0200ef44(control, (short)(reverse ? -256 : 256), y);
  else
    target_0200ef44(control, -12, (short)(reverse ? y + 192 : y - 192));
  target_0200f084(control, -12, y, 8, 4);
  {
    MemberCallbackRecord p = {target_0220b5e0[104].functionAddress,
                              target_0220b5e0[104].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[101].functionAddress,
                              target_0220b5e0[101].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
  target_0200ea20(control, 1);
  target_0200e814(control);
}
