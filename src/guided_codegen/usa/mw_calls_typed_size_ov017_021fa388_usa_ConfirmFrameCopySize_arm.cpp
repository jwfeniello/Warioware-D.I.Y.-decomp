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
extern int target_021a2ba4;
int target_02031408(u8 *, int), target_02031200(u8 *, int, int),
    target_02030fec(u8 *, int);
void target_0200e560(u8 *, int, int);
}

extern "C" void ov017_021fa388_usa_ConfirmFrameCopySize(u8 *scene, u8 *button) {
  int frames;
  int space;
  u8 **owner;
  owner = (u8 **)(target_021cad24 + 0xb2c);
  frames = target_02031458(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  space = target_0203135c(*owner);
  if (target_02031408(*owner, target_021a2c64) == 1)
    space += target_02031200(*owner, target_021a2c64, target_021a2ba0);
  if (space < *(int *)(scene + 0xfbcc) * frames) {
    target_02005ba4(scene + 0x2668, 3);
    target_02038ab8(scene, 0x100001, scene + 0x2604, 512);
    MemberCallbackRecord cb = target_02205524[61];
    cb.encodedThisAdjustment -= 112;
    target_02038514(scene, target_020bfc00, cb);
    return;
  }
  scene[88] |= 128;
  target_02037bd4(scene, button, 0, 1, 0);
  target_0200f084(scene + 0xa918, 72, 0, 8, 4);
  target_0200ee5c(scene + 0xc84, 0, target_020bfc00);
  target_0200f274(scene + 56, 8);
  int size = target_02030fec(*owner, target_021a2c64);
  if (size == target_02030fec(*owner, target_021a2ba4)) {
    target_0200ee2c(scene + 0x32d0, 0);
    MemberCallbackRecord cb = target_02205524[60];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  } else {
    target_0200e560(scene + 0x8c70, 0, 0);
    target_0200e560(scene + 0x8de0, 0, 0);
    MemberCallbackRecord cb = target_02205524[32];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  }
}
