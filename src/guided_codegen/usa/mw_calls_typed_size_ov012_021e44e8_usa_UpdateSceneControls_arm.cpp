#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021cad24[];
extern u8 target_021ecd00[];
void target_0200ee2c(u8 *, int);
void target_0200f274(u8 *, int);
}
extern "C" void ov012_021e44e8_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_0200ee2c(editor + 0x18984, 0);
  *(u8 *)(editor + 0xcb0) = (*(u8 *)(editor + 0xcb0) & ~1);
  *(u8 *)(editor + 0x58) = (*(u8 *)(editor + 0x58) | 128);
  target_0200f274(editor + 0x38, 8);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x320);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xec) = callback;
  }
  *(int *)(editor + 0x1e824) =
      *(u8 *)(((*(int *)(target_021cad24 + 0xb2c) + 57344) + 1541));
  *(int *)(editor + 0x182f8) = 0;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x368);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x18348) = callback;
  }
}
