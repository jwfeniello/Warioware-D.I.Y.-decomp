#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021eb480[];
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov004_021e7974_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  *(u8 *)(editor + 0x23a9c) = 3;
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x239e0, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021eb480 + 0xc8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x23a94) = callback;
  }
  *(u8 *)(editor + 0x2b4a) = 1;
}
