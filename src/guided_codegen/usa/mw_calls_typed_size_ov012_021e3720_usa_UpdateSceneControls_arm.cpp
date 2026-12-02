#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ecd00[];
void target_0200f084(u8 *, short, int, unsigned short, u8);
void target_0200f274(u8 *, int);
}
extern "C" void ov012_021e3720_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_0200f274(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x1e8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  target_0200f084(editor + 0x997c, 0, 0, 8, 4);
}
