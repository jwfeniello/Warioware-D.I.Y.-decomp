#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021eb480[];
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov004_021e854c_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  *(u8 *)(editor + 0x23a9c) = 5;
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x239e0, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021eb480 + 0x288);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x23a94) = callback;
  }
  *(int *)(editor + 0x23aa8) = 48;
  target_02005f8c(target_020ca010, 16);
}
