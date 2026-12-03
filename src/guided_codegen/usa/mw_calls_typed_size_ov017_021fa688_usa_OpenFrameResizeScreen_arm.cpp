#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
unsigned short target_0203135c(u8 *), target_0203127c(u8 *, int);
int target_02031458(u8 *, int, int), target_02031868(int);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_0202ed94(u8 *, int, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_021ff414(u8 *, int), target_0200f274(u8 *, int),
    target_021ff348(u8 *, int), target_0200ee2c(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200f084(u8 *, int, int, int, int);
}
extern "C" {
extern u8 target_021a2760[];
extern int target_021a2ba4;
signed char target_02030fec(u8 *, int);
void target_021fdac4(u8 *), target_021fdb10(u8 *), target_021fe324(u8 *, int),
    target_021fde64(u8 *, int), target_021ff4e0(u8 *, int),
    target_02011960(u8 *, int, int), target_0200e460(u8 *),
    target_0200ea20(u8 *, int), target_020176c4(u8 *, u8 *);
u8 *target_0200c3cc(u8 *, int);
}

extern "C" void ov017_021fa688_usa_OpenFrameResizeScreen(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  signed char dest = target_02030fec(*owner, target_021a2c64);
  signed char source = target_02030fec(*owner, target_021a2ba4);
  int large = dest >= source ? dest : source;
  int small = dest <= source ? dest : source;
  if (dest < source)
    target_021fdac4(scene);
  else
    target_021fdb10(scene);
  target_021fe324(scene, large);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  target_021fde64(scene, dest);
  target_021ff4e0(scene, dest);
  target_02011960(scene + 0x8c70, 0, *(int *)(scene + 0xfbd0));
  *(short *)(scene + 0x8df4) = 128;
  *(short *)(scene + 0x8df6) = 96;
  target_02011960(scene + 0x8de0, 0, small);
  unsigned short extent = (small + 1) * 8 + 2;
  *(unsigned short *)(scene + 0x8dfa) = extent;
  *(unsigned short *)(scene + 0x8dfc) = extent;
  {
    MemberCallbackRecord cb = target_02205524[58];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x8e3c) = cb;
  }
  target_0200ee2c(scene + 0x3160, 1);
  target_0200ee2c(scene + 0x3440, 1);
  target_0200e460(scene + 0x3160);
  target_0200e460(scene + 0x3440);
  target_0200ea20(scene + 0x2678, 1);
  target_0200ea20(scene + 0x35b0, 0);
  target_0200ea20(scene + 0x8a28, 1);
  {
    MemberCallbackRecord cb = target_02205524[57];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[56];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13484) = cb;
  }
  target_020176c4(
      scene + 0x22e4,
      target_0200c3cc(target_021a2760, dest < source ? 0x110003 : 0x110004));
}
