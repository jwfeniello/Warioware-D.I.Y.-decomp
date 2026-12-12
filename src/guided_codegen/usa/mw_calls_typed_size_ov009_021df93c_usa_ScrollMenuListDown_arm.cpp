/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollMenuListDown ov009_021df93c_usa_ScrollMenuListDown
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void PlaySoundEffect(u8 *, int);
}

extern "C" void ScrollMenuListDown(u8 *s, u8 *button) {
  PlaySoundEffect(s + 0x120, 5);
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  MemberCallbackRecord callback0, callback1, callback2;
  callback0 = target_021e1b80[26];
  callback0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 116) = callback0;
  callback1 = target_021e1b80[25];
  callback1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 124) = callback1;
  callback2 = target_021e1b80[24];
  callback2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 92) = callback2;
  (*(int *)(s + 0x11268)) += 19;
  (*(int *)(s + 0x1126c)) = (*(int *)(s + 0x11264));
  int max = ((*(int *)(s + 0x11258)) - 7) * 19;
  if ((*(int *)(s + 0x11268)) > max)
    (*(int *)(s + 0x11268)) = max;
  (*(int *)(s + 0x11270)) = 8;
  (*(int *)(s + 0x11274)) = 8;
  PlaySoundEffect(s + 0x120, 5);
}
