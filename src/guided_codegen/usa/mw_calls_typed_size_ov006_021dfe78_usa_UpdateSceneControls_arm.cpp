#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e17a0[];
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov006_021dfe78_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x5438, 2, 16, 8, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e17a0 + 0x110);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x54ec) = callback;
  }
  *(u8 *)(editor + 0x11be0) = (*(int *)(editor + 0x11be8) == 1 ? 1 : 0);
}
