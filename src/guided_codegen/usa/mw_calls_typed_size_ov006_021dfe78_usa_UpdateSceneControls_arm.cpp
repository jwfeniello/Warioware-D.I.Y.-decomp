/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021dfe78 ov006_021dfe78_usa_UpdateSceneControls
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e17a0[];
void ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" void UpdateSceneControls_021dfe78(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ShowControlWithParams(editor + 0x5438, 2, 16, 8, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e17a0 + 0x110);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x54ec) = callback;
  }
  *(u8 *)(editor + 0x11be0) = (*(int *)(editor + 0x11be8) == 1 ? 1 : 0);
}
