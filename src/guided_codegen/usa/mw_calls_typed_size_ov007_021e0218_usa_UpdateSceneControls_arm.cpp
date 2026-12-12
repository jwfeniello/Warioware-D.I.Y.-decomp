/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e0218 ov007_021e0218_usa_UpdateSceneControls
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define HideBgLayers_021e2bb4 target_021e2bb4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e5260[];
void SetSpriteAnimationIndex(u8 *, int);
void SetEntryAnimation(u8 *, int, int);
void HideBgLayers_021e2bb4(u8 *);
}
extern "C" void UpdateSceneControls_021e0218(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 1, 1, 2);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x68);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  SetSpriteAnimationIndex(editor + 0x3cf4, 92);
  SetEntryAnimation(editor + 0x85bc, 0, 0);
  SetEntryAnimation(editor + 0xb1f4, 0, 0);
  SetEntryAnimation(editor + 0xae3c, 0, 0);
  SetEntryAnimation(editor + 0xafac, 0, 0);
  *(u8 *)(editor + 0x11c3c) = 0;
  HideBgLayers_021e2bb4(editor);
}
