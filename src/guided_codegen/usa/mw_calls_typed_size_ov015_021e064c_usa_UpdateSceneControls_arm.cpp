#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e3040[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov015_021e064c_usa_UpdateSceneControls(u8 *editor) {
  target_0200f274(editor + 0x16454, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e3040 + 0x30);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x16508) = callback;
  }
  target_0200ee2c(editor + 0x21084, 0);
  target_0200ee2c(editor + 0x21364, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
