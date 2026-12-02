#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2180[];
}
extern "C" void ov027_021e0684_usa_UpdateSceneControls(u8 *editor,
                                                       u8 *control) {
  target_02037bd4(editor, control, 1, 1, 2);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2180 + 0x198);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(u8 *)(editor + 0xd15c) = 1;
}
