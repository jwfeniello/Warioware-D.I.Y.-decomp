#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern int target_020c94f4[];
extern u8 target_021a0b20[], target_021a0ad0[];
extern MemberCallbackRecord target_021e53f0[];
void target_02008fac(u8 *, int, u8 *), target_0200ea20(u8 *, int),
    target_0200f274(u8 *, int), target_021e0694(u8 *);
}

extern "C" void ov016_021e2abc_usa_InitializeSceneSelectionWidgets(u8 *s) {
  target_020c94f4[99] = 1;
  target_020c94f4[69] = 0;
  target_02008fac(target_021a0b20, 0, s + 0x2538);
  target_02008fac(target_021a0ad0, 0, s + 0x25b0);
  target_0200ea20(s + 0x64b8, 1);
  target_0200ea20(s + 0x8a58, 1);
  target_0200ea20(s + 0x8ca0, 0);
  for (int i = 0; i < 9; i++) {
    u8 *widget = s + 0x6590 + i * 0x170;
    target_0200ea20(widget, 0);
    *(int *)(widget + 0xf4) = 0;
  }
  u8 *widget = s + 0x8b30;
  target_0200ea20(widget, 0);
  *(int *)(widget + 0xf4) = 0;
  for (int i = 0; i < 2; i++)
    *(int *)(s + i * 0x170 + 0x8e6c) = 0;
  target_0200ea20(s + 0x9058, 1);
  target_0200f274(s + 0x9058, 30);
  MemberCallbackRecord action = target_021e53f0[27];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x910c) = action;
  s[0xc6dc] = 0;
  target_021e0694(s);
}
