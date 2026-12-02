#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];

extern u8 target_021e5540[];
void target_02005bb0(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}

extern "C" void ov008_021e0474_usa_ResetSceneControls(u8 *editor, u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x2fa44, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5540 + 0xd0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x2faf8) = callback;
  }
  target_02005bb0(editor + 0x2265c, 16);
  *(int *)(target_0219f010 + 0xd8) = 0;
  target_0219f010[0xd3] = 0;
}
