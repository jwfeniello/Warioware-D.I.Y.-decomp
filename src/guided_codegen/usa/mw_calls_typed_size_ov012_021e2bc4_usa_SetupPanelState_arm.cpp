/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupPanelState_021e2bc4 ov012_021e2bc4_usa_SetupPanelState
#define SetSpriteAnimationIndex target_0200aa2c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];
extern MemberCallbackRecord target_021ecd00[];
void SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void SetupPanelState_021e2bc4(u8 *editor, u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  {
    MemberCallbackRecord selected = target_021ecd00[29];
    selected.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0x6c) = selected;
  }
  *(int *)(editor + 0x1e81c) = 1;
  *(u8 *)(target_0219f010 + 0xd3) = 1;
  *(u8 *)(editor + 0x11558) = (*(u8 *)(editor + 0x11558) & ~4);
  SetSpriteAnimationIndex(editor + 0x115f4, 116);
  *(int *)(editor + 0x11628) = 8192;
}
