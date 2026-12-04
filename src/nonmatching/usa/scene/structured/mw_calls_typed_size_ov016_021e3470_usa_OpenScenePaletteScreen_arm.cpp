#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 enabled : 1, rest : 7;
};
extern "C" {
extern int target_020c94f4[];
extern int target_021a2c90, target_021e41ec[], target_021a2c24;
extern short target_021e41a0[];
extern u8 target_021e6108[], target_021a0ad0[], target_021a2760[];
extern MemberCallbackRecord target_021e53f0[];
void target_0200136c(u8 *), target_02009380(u8 *, int, int, int),
    target_021e2e78(u8 *), target_02038bbc(u8 *, u8 *, u8 *),
    target_0200ea20(u8 *, int), target_0200e4a4(u8 *), target_02038c68(u8 *),
    target_020116a4(u8 *, int), target_0200ee2c(u8 *, int),
    target_021e3684(u8 *, int), target_021e37c4(u8 *, int);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov016_021e3470_usa_OpenScenePaletteScreen(u8 *s) {
  target_0200136c(target_021e6108);
  target_020c94f4[78] = (target_020c94f4[78] & ~1) | 8;
  target_020c94f4[4] = (((volatile int *)target_020c94f4)[4] & ~8) | 4;
  int mode = *(volatile int *)&target_021a2c90;
  target_02009380(target_021a0ad0, target_021e41ec[mode + 6], 0, 0);
  target_021e2e78(s);
  target_02038bbc(
      s, s + 0x24e8,
      target_0200c3cc(target_021a2760, 0x90000 + (target_021a2c90 + 5)));
  target_0200e4a4(s + 0xc84);
  ((Flags *)(s + 0xcb0))->enabled = 1;
  target_02038c68(s);
  target_0200ea20(s + 0x5b40, 1);
  target_020116a4(s + 0x5b40, 0);
  target_0200ea20(s + 0x6068, 1);
  target_0200ea20(s + 0x61d8, 1);
  target_0200ea20(s + 0x5618, 1);
  for (int i = 0; i < 3; i++) {
    int shown = i != 0;
    target_0200ea20(s + 0x56f0 + i * 0x170, shown);
    target_0200ee2c(s + 0x56f0 + i * 0x170, shown);
  }
  target_0200ea20(s + 0x2628, 1);
  *(short *)(s + 0x263e) = 0;
  for (int i = 0; i < 8; i++) {
    MemberCallbackRecord action;
    action.functionAddress =
        ((volatile MemberCallbackRecord *)target_021e53f0)[22].functionAddress;
    action.encodedThisAdjustment =
        ((volatile MemberCallbackRecord *)target_021e53f0)[22]
            .encodedThisAdjustment;
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + i * 0x170 + 0x276c) = action;
  }
  target_0200ea20(s + 0x3280, 0);
  target_0200ea20(s + 0x4328, 1);
  target_0200ea20(s + 0x4f80, 0);
  target_021e3684(s, *(int *)(s + 0xc6d0));
  target_021e37c4(s, *(int *)(s + 0xc6d4));
}