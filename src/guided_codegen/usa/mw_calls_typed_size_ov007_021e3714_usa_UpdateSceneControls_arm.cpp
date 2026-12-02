#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e5260[];
void target_0200aa2c(u8 *, int);
void target_02011960(u8 *, int, int);
}
extern "C" void ov007_021e3714_usa_UpdateSceneControls(u8 *editor) {
  target_02011960(editor + 0x2734, 2, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x58);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x27a0) = callback;
  }
  target_0200aa2c(editor + 0x3cf4, 92);
  target_02011960(editor + 0x85bc, 0, 0);
  target_02011960(editor + 0xb1f4, 0, 0);
  target_02011960(editor + 0xae3c, 0, 0);
  target_02011960(editor + 0xafac, 0, 0);
  *(u8 *)(editor + 0x11c3c) = 0;
}
