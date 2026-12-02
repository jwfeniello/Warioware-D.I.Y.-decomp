#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e3440[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov013_021e0c78_usa_UpdateSceneControls(u8 *editor) {
  target_0200f274(editor + 0xcfd8, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e3440 + 0x78);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xd08c) = callback;
  }
  target_0200ee2c(editor + 0x17c08, 0);
  target_0200ee2c(editor + 0x17ee8, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
}
