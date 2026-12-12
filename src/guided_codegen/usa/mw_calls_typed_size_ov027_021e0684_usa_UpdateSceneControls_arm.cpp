/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0684 ov027_021e0684_usa_UpdateSceneControls
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2180[];
}
extern "C" void UpdateSceneControls_021e0684(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 1, 1, 2);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2180 + 0x198);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(u8 *)(editor + 0xd15c) = 1;
}
