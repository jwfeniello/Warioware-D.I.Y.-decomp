#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void target_02005ba4(u8 *, int);
}
extern "C" {
extern u8 target_020c97d8[];
unsigned short *target_020059b4(u8 *);
}
extern "C" {
void target_02011960(u8 *, int, int), target_02005bb0(u8 *, int),
    target_0200f084(u8 *, short, short, int, int);
extern u8 target_021a5855[], target_021a58d5[], target_021cad24[];
}

extern "C" void ov009_021dfd90_usa_BeginScrollBarDrag(u8 *s, u8 *w) {
  MemberCallbackRecord a, b;
  a = target_021e1b80[21];
  a.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(w + 116) = a;
  b = target_021e1b80[20];
  b.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(w + 92) = b;
  target_02005ba4(s + 0x120, 5);
  for (int i = 1; i <= 9; i++)
    target_02011960(s + 0xd4c8 + i * 368, 0, 1);
  (*(int *)(s + 0x11278)) = target_020059b4(target_020c97d8)[0];
  (*(int *)(s + 0x1127c)) = target_020059b4(target_020c97d8)[1];
  (*(int *)(s + 0x11280)) = *(short *)(s + 0xd64e);
  target_02005ba4(s + 0x120, 44);
  target_02005ba4(s + 0x120, 46);
  s[0x112b4] = 0;
}
