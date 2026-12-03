#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int target_020c94f4[];
extern MemberCallbackRecord target_020bfc00, target_021e53f0[];
void target_021e1868(u8 *, u8 *), target_0200d814(u8 *),
    target_0200d75c(u8 *, u16, int, int, int, int),
    target_0200d7bc(u8 *, u16, int, int, int, int, int, int),
    target_0200f274(u8 *, u16);
void *target_02088374(void *, u16);
int target_0204f2b4(void *);
}

extern "C" void ov016_021e18f0_usa_PlayTimedWidgetSequence(u8 *s, u8 *widget) {
  target_021e1868(s, widget);
  target_020c94f4[78] = target_020c94f4[78] | 1;
  target_020c94f4[4] = ((volatile int *)target_020c94f4)[4] | 5;
  {
    int fn = ((volatile int *)&target_020bfc00)[0],
        adjustment = ((volatile int *)&target_020bfc00)[1];
    ((int *)(widget + 92))[0] = fn;
    ((int *)(widget + 92))[1] = adjustment;
  }
  {
    int fn = ((volatile int *)&target_020bfc00)[0],
        adjustment = ((volatile int *)&target_020bfc00)[1];
    ((int *)(widget + 180))[0] = fn;
    ((int *)(widget + 180))[1] = adjustment;
  }
  *(int *)(s + 0x6f24) = 1;
  u16 duration = 0;
  u8 *clip = *(u8 **)(s + 0x6e34);
  if (clip)
    duration = target_0204f2b4(
        target_02088374(*(void **)(s + 0x24d4), *(u16 *)(clip + 8)));
  target_0200d814(s + 0x6a04);
  target_0200d75c(s + 0x6a04, 0, -1, 0, 0, 0);
  target_0200d7bc(s + 0x6a04, 20, -1, 0, 0, 0, 1, 245);
  target_0200d7bc(s + 0x6a04, 46, -1, 0, 0, 0, 1, 246);
  target_0200d7bc(s + 0x6a04, 72, -1, 0, 0, 0, 1, 247);
  target_0200d7bc(s + 0x6a04, duration, -1, 0, 0, 1, 1, 248);
  target_0200d75c(s + 0x6a04, duration + 10, -1, 0, -16, 1);
  target_0200d814(s + 0x6b74);
  target_0200d75c(s + 0x6b74, 0, -1, 0, 0, 0);
  target_0200d75c(s + 0x6b74, duration, -1, 0, 0, 1);
  target_0200d75c(s + 0x6b74, duration + 10, -1, 0, 16, 1);
  target_0200f274(s + 56, duration + 40);
  {
    MemberCallbackRecord action = target_021e53f0[25];
    action.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(s + 0xec) = action;
  }
}
