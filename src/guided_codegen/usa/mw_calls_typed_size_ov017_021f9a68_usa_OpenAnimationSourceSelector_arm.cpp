#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern int target_021a2ba4, target_021a2c64;
extern u8 target_021cad24[], target_020c94f4[];
extern MemberCallbackRecord target_02205524[];
int target_02030964(u8 *, int);
void target_021fdb5c(u8 *), target_021fdf0c(u8 *), target_021fe008(u8 *),
    target_021fe09c(u8 *), target_021fe200(u8 *), target_021fe8a8(u8 *),
    target_021fe98c(u8 *), target_021fe9f0(u8 *), target_0200e360(u8 *),
    target_0200ea20(u8 *, int), target_0200e4a4(u8 *), target_0200e47c(u8 *),
    target_0200ee2c(u8 *, int), target_0200f084(u8 *, int, int, int, int),
    target_020176c4(u8 *, int), target_02011960(u8 *, int, int),
    target_02012198(u8 *, int, int, int, int);
}

extern "C" void ov017_021f9a68_usa_OpenAnimationSourceSelector(u8 *s) {
  s[0x58] &= ~128;
  int find = target_021a2ba4 == -1;
  if (find) {
    for (int i = 0; i < 15; i++)
      if (target_02030964(*(u8 **)(target_021cad24 + 0xb2c), i) &&
          target_021a2c64 != i) {
        target_021a2ba4 = i;
        break;
      }
  }
  target_021fdb5c(s);
  target_021fdf0c(s);
  target_021fe008(s);
  target_021fe09c(s);
  target_021fe200(s);
  target_021fe8a8(s);
  if (find)
    target_021fe98c(s);
  target_021fe9f0(s);
  target_0200e360(s + 0xc84);
  target_0200ea20(s + 0x3160, target_021a2ba4 != -1);
  target_0200ea20(s + 0x32d0, 1);
  target_0200e4a4(s + 10064);
  target_0200e4a4(s + 10432);
  target_0200e4a4(s + 10800);
  target_0200e4a4(s + 11168);
  target_0200e4a4(s + 11904);
  target_0200e4a4(s + 12272);
  target_0200e47c(s + 0x3160);
  target_0200ee2c(s + 0x32d0, 1);
  target_0200e4a4(s + 0x3440);
  target_0200f084(s + 0xa918, 72, 0, 8, 4);
  target_0200e360(s + 0xa918);
  target_0200ea20(s + 9848, 1);
  target_0200ea20(s + 13744, 0);
  target_0200ea20(s + 26472, 1);
  target_0200ea20(s + 35368, 0);
  target_0200ea20(s + 44976, 0);
  target_0200ea20(s + 61488, 0);
  target_020176c4(s + 0x22e4, target_0200c3cc(target_021a2760, 0x110001));
  target_02011960(s + 0x3160, 0, 0);
  MemberCallbackRecord cb0 = target_02205524[70];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 12748) = cb0;
  MemberCallbackRecord cb1 = target_02205524[51];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 13116) = cb1;
  if (*(int *)(target_020c94f4 + 12))
    target_02012198(s + 0xf7d8, 1, 16, 1, 1);
}
