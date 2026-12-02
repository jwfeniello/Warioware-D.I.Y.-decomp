#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2b6e[];
extern u8 target_021e2c00[];
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov014_021e0538_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x69c4, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0x130);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x6a78) = callback;
  }
  target_02005f8c(target_020ca010, 16);
  *(u8 *)(target_021a2b6e) = 1;
}
