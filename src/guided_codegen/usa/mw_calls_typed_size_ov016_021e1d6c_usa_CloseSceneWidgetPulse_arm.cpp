#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[], target_020bfc00;
extern int target_020c94f4[];
extern u8 target_021a0b48[], target_0219f010[];
void target_020116a4(u8 *, int), target_0200ee98(u8 *),
    target_0200ea20(u8 *, int), target_0200d814(u8 *),
    target_0200d78c(u8 *, unsigned short, int, int, int, int, int),
    target_0200f274(u8 *, int), target_02008fac(u8 *, int, u8 *),
    target_02005ba4(u8 *, int);
}
extern "C" {
void target_021e2d30(u8 *, u8 *), target_021e1f44(u8 *, u8 *);
}

extern "C" void ov016_021e1d6c_usa_CloseSceneWidgetPulse(u8 *s, u8 *widget) {
  ((volatile int *)target_020c94f4)[78] =
      (((volatile int *)target_020c94f4)[78] | 1) & ~4;
  {
    int fn = ((volatile int *)&target_020bfc00)[0],
        adj = ((volatile int *)&target_020bfc00)[1];
    ((int *)(widget + 92))[0] = fn;
    ((int *)(widget + 92))[1] = adj;
  }
  {
    int fn = ((volatile int *)&target_020bfc00)[0],
        adj = ((volatile int *)&target_020bfc00)[1];
    ((int *)(widget + 180))[0] = fn;
    ((int *)(widget + 180))[1] = adj;
  }
  target_020116a4(s + 0x64b8, 1);
  target_0200ea20(s + 0x6fa0, 0);
  target_0200ea20(s + 0x7110, 0);
  *(unsigned short *)(s + 0x6864) &= ~0xc00;
  *(unsigned short *)(s + 0x69d4) &= ~0xc00;
  target_021e2d30(s, s + 0x6700);
  target_021e2d30(s, s + 0x6870);
  *(int *)(s + 0xc6e0) = 0;
  target_021e1f44(s, s + 0x7280);
  target_0200ea20(s + 0x7280, 1);
  u8 *track = s + 0x72a4;
  if (track) {
    target_0200d814(track);
    target_0200d78c(track, 0, -1, 0, 0, 0, 1);
    target_0200d78c(track, 8, -1, 0, 0, 0, 9);
    track[8] |= 2;
  } else
    target_0200f274(s + 0x7280, 60);
  {
    MemberCallbackRecord action = target_021e53f0[39];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x7324) = action;
  }
  target_0200f274(s + 56, 60);
  {
    MemberCallbackRecord action = target_021e53f0[38];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
  target_02005ba4(s + 0x120, 243);
  *(int *)(target_0219f010 + 216) = 0;
  target_0219f010[211] = 0;
}
