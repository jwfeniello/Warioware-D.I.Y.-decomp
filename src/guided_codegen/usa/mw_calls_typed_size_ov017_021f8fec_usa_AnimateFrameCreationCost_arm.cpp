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

extern "C" void ov017_021f8fec_usa_AnimateFrameCreationCost(u8 *scene) {
  int timer = *(int *)(scene + 68);
  int used = timer >> 12;
  int cost = target_02031868(scene[0xfbc0]);
  if (cost >= used && (used & 1))
    target_02005ba4(scene + 0x2668, 39);
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (used > cost)
    used = cost;
  target_021ff414(scene, cost + target_0203135c(*owner) - used);
  if (*(int *)(scene + 68) >= (cost + 30) * 4096) {
    *(MemberCallbackRecord *)(scene + 148) = target_020bfc00;
    target_021a2ba0 = *(int *)(scene + 0xfbd0);
    scene[88] |= 128;
    target_0200f274(scene + 56, 8);
    {
      MemberCallbackRecord cb = target_02205524[84];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(scene + 236) = cb;
    }
    target_021ff348(scene, cost + target_0203135c(*owner) - used);
    target_0200ee2c(scene + 0x2750, 0);
    target_0200ee2c(scene + 0x2ff0, 0);
    target_0200ee5c(scene + 0x9ec8, 0, target_020bfc00);
    {
      MemberCallbackRecord cb = target_02205524[83];
      cb.encodedThisAdjustment -= 112;
      target_0200ee5c(scene + 0xa280, 0, cb);
    }
    target_0200f084(scene + 0xa918, 72, 0, 8, 4);
  }
}
