/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginScrollBarDrag ov009_021dfd90_usa_BeginScrollBarDrag
#define PlaySoundEffect target_02005ba4
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define SetEntryAnimation target_02011960
#define PlaySoundEffectAlt target_02005bb0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void PlaySoundEffect(u8 *, int);
}
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(u8 *);
}
extern "C" {
void SetEntryAnimation(u8 *, int, int), PlaySoundEffectAlt(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
extern u8 target_021a5855[], target_021a58d5[], gSaveManagerHigh[];
}

extern "C" void BeginScrollBarDrag(u8 *s, u8 *w) {
  MemberCallbackRecord a, b;
  a = target_021e1b80[21];
  a.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(w + 116) = a;
  b = target_021e1b80[20];
  b.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(w + 92) = b;
  PlaySoundEffect(s + 0x120, 5);
  for (int i = 1; i <= 9; i++)
    SetEntryAnimation(s + 0xd4c8 + i * 368, 0, 1);
  (*(int *)(s + 0x11278)) = GetTouchPosition(gTouchInput)[0];
  (*(int *)(s + 0x1127c)) = GetTouchPosition(gTouchInput)[1];
  (*(int *)(s + 0x11280)) = *(short *)(s + 0xd64e);
  PlaySoundEffect(s + 0x120, 44);
  PlaySoundEffect(s + 0x120, 46);
  s[0x112b4] = 0;
}
