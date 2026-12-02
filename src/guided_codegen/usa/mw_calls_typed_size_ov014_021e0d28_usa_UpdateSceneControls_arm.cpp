#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2c00[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov014_021e0d28_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  target_0200f274(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2c00 + 0x138);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  target_0200ee2c(editor + 0x5c74, 0);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
}
