#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_021a2c24[];
extern u8 target_021ef7c0[];
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov002_021e4258_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  *(u8 *)(editor + 0x59) = ((*(u8 *)(editor + 0x59) & ~1) | 1);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  target_02012198(editor + 0x2208c, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ef7c0 + 0x2b8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x22140) = callback;
  }
  if (*(int *)(target_021a2c24) != 2)
    return;
  target_02005f8c(target_020ca010, 16);
}
