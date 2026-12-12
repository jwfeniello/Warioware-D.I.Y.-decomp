/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e3714 ov007_021e3714_usa_UpdateSceneControls
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e5260[];
void SetSpriteAnimationIndex(u8 *, int);
void SetEntryAnimation(u8 *, int, int);
}
extern "C" void UpdateSceneControls_021e3714(u8 *editor) {
  SetEntryAnimation(editor + 0x2734, 2, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x58);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x27a0) = callback;
  }
  SetSpriteAnimationIndex(editor + 0x3cf4, 92);
  SetEntryAnimation(editor + 0x85bc, 0, 0);
  SetEntryAnimation(editor + 0xb1f4, 0, 0);
  SetEntryAnimation(editor + 0xae3c, 0, 0);
  SetEntryAnimation(editor + 0xafac, 0, 0);
  *(u8 *)(editor + 0x11c3c) = 0;
}
