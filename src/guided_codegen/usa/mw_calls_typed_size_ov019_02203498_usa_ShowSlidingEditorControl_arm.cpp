
#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void target_0200ef44(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int), target_0200e814(u8 *);
}
extern "C" void ov019_02203498_usa_ShowSlidingEditorControl(u8 *editor,
                                                            u8 *control,
                                                            int reverse,
                                                            int horizontal) {
  if (horizontal)
    target_0200ef44(control, (short)(reverse ? -256 : 256), 0);
  else
    target_0200ef44(control, 0, (short)(reverse ? 0 + 192 : 0 - 192));
  target_0200f084(control, 0, 0, 8, 4);
  {
    MemberCallbackRecord p = {target_0220b5e0[42].functionAddress,
                              target_0220b5e0[42].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0x5c) = p;
  }
  {
    MemberCallbackRecord p = {target_0220b5e0[41].functionAddress,
                              target_0220b5e0[41].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(control + 0xb4) = p;
  }
  target_0200ea20(control, 1);
  target_0200e814(control);
}
