/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateRecordControls ov007_021e0158_usa_ActivateRecordControls
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define ScrollSelectedRecordIntoView target_021e3f40
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021e5260[];
void SetSpriteAnimationIndex(u8 *, int);
void SetEntryAnimation(u8 *, int, int);
void ScrollSelectedRecordIntoView(u8 *);
}

extern "C" void ActivateRecordControls(u8 *editor,
                                                          u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021e5260 + 0x120);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = callback;
  }
  SetSpriteAnimationIndex(editor + 0x3cf4, 94);
  SetEntryAnimation(editor + 0x85bc, 0, 1);
  SetEntryAnimation(editor + 0xb1f4, 0, 1);
  SetEntryAnimation(editor + 0xae3c, 0, 1);
  SetEntryAnimation(editor + 0xafac, 0, 1);
  *(u8 *)(editor + 0x11c3c) = 1;
  ScrollSelectedRecordIntoView(editor);
}
