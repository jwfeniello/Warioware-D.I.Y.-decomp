/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseRecordSlotDialog ov008_021e1f98_usa_CloseRecordSlotDialog
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define MemCopy32 target_020955c4
#define SetRecordSlotHalfword target_0202a3dc
#define PlaySoundEffect target_02005ba4
#define GetSaveRecordSize target_0202d410
#define GetRecordSlotHalfword target_0202a3f0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_021a2c34, target_021a2bec, target_021a2bf0;
extern u8 gSaveManager[], gSaveManagerHigh[];
extern MemberCallbackRecord target_021e5540[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    MemCopy32(u8 *, u8 *, unsigned), SetRecordSlotHalfword(u8 *, int, int, int),
    SetAnimationActive(u8 *, int), RestartControlAnimation(u8 *, int),
    PlaySoundEffect(u8 *, int);
unsigned GetSaveRecordSize(int);
short GetRecordSlotHalfword(u8 *, int, int);
}

extern "C" void CloseRecordSlotDialog(u8 *s) {
  RestartControlAnimation(s + 0x2fb50, 8);
  MemberCallbackRecord cb = target_021e5540[25];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x2fc04) = cb;
  SetAnimationActive(s + 0x3a780, 0);
  SetAnimationActive(s + 0x3aa60, 0);
  s[0xcb0] &= ~1;
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  SetAnimationActive(s + 0x241fc, 1);
  SetAnimationActive(s + 0x2464c, 0);
}
