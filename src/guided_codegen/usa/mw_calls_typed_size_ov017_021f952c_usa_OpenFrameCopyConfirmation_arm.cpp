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
struct Active {
  u8 bit : 1, rest : 7;
};
extern "C" {
extern int target_021a2ba4;
unsigned short target_02031200(u8 *, int, int);
void target_0200ea20(u8 *, int);
}

extern "C" void ov017_021f952c_usa_OpenFrameCopyConfirmation(u8 *scene,
                                                             u8 *button) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  *(int *)(scene + 0xfbcc) =
      target_02031200(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0));
  u8 *save = *owner;
  int frame = *(volatile int *)(scene + 0xfbd0);
  int object = target_021a2c64;
  unsigned needed = target_02031200(save, object, frame);
  bool enough = (needed <= target_0203135c(save)) ? 1 : 0;
  if (!enough) {
    target_02005ba4(scene + 0x2668, 3);
    target_02038ab8(scene, 0x100002, scene + 0x2618, 512);
    MemberCallbackRecord cb = target_02205524[78];
    cb.encodedThisAdjustment -= 112;
    target_02038514(scene, target_020bfc00, cb);
    return;
  }
  target_02037bd4(scene, button, 0, 1, 0);
  ((Active *)(scene + 10108))->bit = 0;
  ((Active *)(scene + 10476))->bit = 0;
  ((Active *)(scene + 11580))->bit = 0;
  ((Active *)(scene + 11948))->bit = 0;
  ((Active *)(scene + 12316))->bit = 0;
  ((Active *)(scene + 12684))->bit = 1;
  ((Active *)(scene + 13052))->bit = 1;
  ((Active *)(scene + 13420))->bit = 0;
  target_0200ea20(scene + 0x3160, 1);
  target_0200ea20(scene + 0x32d0, 1);
  target_0200ee5c(scene + 0x9ec8, 0, target_020bfc00);
  target_0200ee5c(scene + 0xa280, 0, target_020bfc00);
  target_0200f084(scene + 0xa918, 8, 0, 8, 4);
  target_0200f084(scene + 0x35b0, 30, 23, 8, 4);
  {
    MemberCallbackRecord cb = target_02205524[77];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 12748) = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[76];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 13116) = cb;
  }
  scene[88] |= 128;
  target_0200f274(scene + 56, 8);
  {
    MemberCallbackRecord cb = target_02205524[75];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 236) = cb;
  }
}
