#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 target_0219f010[];
extern u8 target_021e3440[];
void target_02005f8c(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}
extern "C" void ov013_021e0548_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02005f8c(target_020ca010, 16);
  target_02012198(editor + 0xc690, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e3440 + 0x138);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0xc744) = callback;
  }
  *(u8 *)(target_0219f010 + 0xd3) = 0;
}
