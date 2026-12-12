/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollListDown ov007_021e18a4_usa_ScrollListDown
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e5260[];
void PlaySoundEffect(u8 *, int);
}

extern "C" void ScrollListDown(u8 *s, u8 *button) {
  PlaySoundEffect(s + 0xf350, 5);
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  MemberCallbackRecord cb0 = target_021e5260[27];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 116) = cb0;
  MemberCallbackRecord cb1 = target_021e5260[26];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 124) = cb1;
  MemberCallbackRecord cb2 = target_021e5260[24];
  cb2.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(button + 92) = cb2;
  (*(int *)(s + 0x11930)) += 16;
  if ((*(int *)(s + 0x11930)) > (*(int *)(s + 0x11938)))
    (*(int *)(s + 0x11930)) = (*(int *)(s + 0x11938));
  *(int *)(s + 0x1193c) = 8;
  *(int *)(s + 0x11934) = *(int *)(s + 0x1192c);
  *(int *)(s + 0x11f7c) = 8;
  PlaySoundEffect(s + 0xf350, 5);
}
