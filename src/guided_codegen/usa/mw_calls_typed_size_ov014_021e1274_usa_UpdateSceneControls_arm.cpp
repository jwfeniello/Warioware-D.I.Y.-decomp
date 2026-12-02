#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2c00[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov014_021e1274_usa_UpdateSceneControls(u8 *editor) {
  target_0200f274(editor + 0x7318, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0xb0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x73cc) = callback;
  }
  target_0200ee2c(editor + 0x11f48, 0);
  target_0200ee2c(editor + 0x12228, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
