#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ecd00[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov012_021e2994_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_0200f274(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x240);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  target_0200ee2c(editor + 0xd6f4, 0);
}
