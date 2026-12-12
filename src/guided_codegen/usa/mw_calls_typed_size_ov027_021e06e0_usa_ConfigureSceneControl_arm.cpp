/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneControl ov027_021e06e0_usa_ConfigureSceneControl
#define HideBgLayers_021e0fd8 target_021e0fd8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e2180[];
void HideBgLayers_021e0fd8(u8 *);
}
extern "C" void ConfigureSceneControl(u8 *editor,
                                                         u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e2180 + 0xb8);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  *(u8 *)(editor + 0xd15c) = 0;
  HideBgLayers_021e0fd8(editor);
}
