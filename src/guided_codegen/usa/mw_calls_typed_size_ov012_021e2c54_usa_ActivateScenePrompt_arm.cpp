/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateScenePrompt ov012_021e2c54_usa_ActivateScenePrompt
#define ActivateButtonAndPlaySound target_02037bd4
#define SetBgLayersVisibility_021e9d74 target_021e9d74
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ecd00[];
extern u8 target_0219f010[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetBgLayersVisibility_021e9d74(u8 *, int);
}

extern "C" void ActivateScenePrompt(u8 *s, u8 *widget) {
  ActivateButtonAndPlaySound(s, widget, 1, 1, 2);
  MemberCallbackRecord action = target_021ecd00[69];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(widget + 0x6c) = action;
  *(int *)(s + 0x1e81c) = 2;
  target_0219f010[0xd3] = 0;
  s[0x11558] |= 4;
  *(int *)(s + 0x11620) = 0;
  SetBgLayersVisibility_021e9d74(s, 0);
}
