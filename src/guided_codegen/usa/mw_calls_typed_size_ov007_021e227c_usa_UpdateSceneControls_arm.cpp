/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e227c ov007_021e227c_usa_UpdateSceneControls
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define HideBgLayers_021e2bb4 target_021e2bb4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 gTouchInput[];
extern u8 target_021e5260[];
u8 *GetTouchPosition(u8 *);
void PlaySoundEffect(u8 *, int);
void HideBgLayers_021e2bb4(u8 *);
}
extern "C" void UpdateSceneControls_021e227c(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x148);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x74) = callback;
  }
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x38);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x5c) = callback;
  }
  u8 *result96 = GetTouchPosition(gTouchInput);
  *(int *)(editor + 0x11f54) = *(unsigned short *)(result96);
  u8 *result116 = GetTouchPosition(gTouchInput);
  *(int *)(editor + 0x11f58) = *(unsigned short *)(result116 + 0x2);
  *(int *)(editor + 0x11f60) = *(short *)(control + 0x14);
  *(u8 *)(editor + 0x11f64) = 1;
  *(int *)(editor + 0x11f30) = 0;
  HideBgLayers_021e2bb4(editor);
  PlaySoundEffect(editor + 0xf350, 56);
  *(int *)(editor + 0x1904c) = -1;
}
