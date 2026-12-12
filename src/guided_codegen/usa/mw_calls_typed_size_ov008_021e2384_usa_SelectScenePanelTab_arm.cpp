/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectScenePanelTab ov008_021e2384_usa_SelectScenePanelTab
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021e5540[];
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int);
}

extern "C" void SelectScenePanelTab(u8 *s, u8 *w) {
  int tab = w[0xbc];
  if (*(int *)(s + 0x2fb20) == tab)
    return;
  *(int *)(s + 0x2fb20) = tab;
  MoveSpriteToObjectPos(s + 0x2565c, s + 0x2537c + tab * 0x170, 8, 4);
  s[0x25688] &= ~1;
  SetControlVisibility(s + 0x273f4, *(int *)(s + 0x2fb20) == 0);
  SetControlVisibility(s + 0x2a5ac, *(int *)(s + 0x2fb20) == 1);
  *(int *)(s + 0x25948) = 0;
  MemberCallbackRecord cb = *(MemberCallbackRecord *)(target_021e5540 + 0x150);
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x25998) = cb;
  PlaySoundEffect(s + 0x22654, 14);
}
