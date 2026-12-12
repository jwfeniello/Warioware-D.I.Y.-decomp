/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRecordIntoSelectedSlot ov008_021e18d0_usa_CopyRecordIntoSelectedSlot
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define ActivateButtonAndPlaySound target_02037bd4
#define MemCopy32 target_020955c4
#define SetRecordSlotHalfword target_0202a3dc
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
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

extern "C" void CopyRecordIntoSelectedSlot(u8 *s, u8 *b) {
  ActivateButtonAndPlaySound(s, b, 0, 1, 0);
  u8 *src = s + 0x24c8 + *(int *)(s + 0x2fb24) * 65536;
  u8 *dst = s + 0x24c8 + target_021a2bec * 65536;
  MemCopy32(src, dst, GetSaveRecordSize(target_021a2c34));
  SetRecordSlotHalfword(
      gSaveManager, target_021a2c34, target_021a2bec,
      GetRecordSlotHalfword(gSaveManager, target_021a2c34, *(int *)(s + 0x2fb24)));
  gSaveManagerHigh[0xb08] = 1;
  SetAnimationActive(s + 0x247bc, 0);
  s[0xcb0] &= ~1;
  s[88] |= 128;
  RestartControlAnimation(s + 56, 9);
  MemberCallbackRecord cb = target_021e5540[31];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 236) = cb;
  PlaySoundEffect(s + 0x22654, 35);
}
