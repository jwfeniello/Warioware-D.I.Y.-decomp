/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeSoundPreviewBank ov027_021e0224_usa_ChangeSoundPreviewBank
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e2180[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MoveWidgetToAbsolutePosition(u8 *, int, int, int, int), PlaySoundEffect(u8 *, int),
    SetControlVisibility(u8 *, int);
}

extern "C" void ChangeSoundPreviewBank(u8 *s, u8 *button) {
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  if (button[188] == 8) {
    for (int i = 10; i <= 14; i++)
      MoveWidgetToAbsolutePosition(s + 0x8d18 + i * 0x170, 0, 24, 6, 4);
    if (++(*(int *)(s + 0xd1d4)) >= 5)
      *(int *)(s + 0xd1d4) = 0;
    PlaySoundEffect(s + 0xd154, 54);
  } else {
    for (int i = 10; i <= 14; i++)
      MoveWidgetToAbsolutePosition(s + 0x8d18 + i * 0x170, 0, -24, 6, 4);
    if (--(*(int *)(s + 0xd1d4)) < 0)
      *(int *)(s + 0xd1d4) = 4;
    PlaySoundEffect(s + 0xd154, 55);
  }
  MemberCallbackRecord action = target_021e2180[27];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x9c2c) = action;
  SetControlVisibility(s + 0xa2a8, 0);
  s[0x98b8] |= 128;
  s[0x9a28] |= 128;
}
