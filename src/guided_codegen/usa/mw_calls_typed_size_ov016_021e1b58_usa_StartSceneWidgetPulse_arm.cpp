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

extern "C" void ov016_021e1b58_usa_StartSceneWidgetPulse(u8 *s, u8 *widget) {
  int i;
  ((volatile int *)target_020c94f4)[78] =
      (((volatile int *)target_020c94f4)[78] | 4) & ~1;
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
  target_020116a4(s + 0x64b8, 0);
  target_0200ee98(s + 0x69e0);
  target_0200ee98(s + 0x6b50);
  target_0200ea20(s + 0x6fa0, 1);
  target_0200ea20(s + 0x7110, 1);
  *(int *)(s + 0xc6e0) = 0;
  u8 *track = s + 0x907c;
  if (track) {
    target_0200d814(track);
    target_0200d78c(track, 0, -1, 0, 0, 0, 0);
    for (i = 15; i < 60; i += 15)
      target_0200d78c(track, i, -1, 0, 0, 0, 8);
    target_0200d78c(track, 60, -1, 0, 0, 0, 0);
  } else
    target_0200f274(s + 0x9058, 60);
  {
    MemberCallbackRecord action = target_021e53f0[48];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x90fc) = action;
  }
  {
    MemberCallbackRecord action = target_021e53f0[40];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0x910c) = action;
  }
  target_02008fac(target_021a0b48, 0, s + 0x2588);
  target_02005ba4(s + 0x120, 369);
  *(int *)(target_0219f010 + 216) = 63;
  target_0219f010[211] = 1;
}
