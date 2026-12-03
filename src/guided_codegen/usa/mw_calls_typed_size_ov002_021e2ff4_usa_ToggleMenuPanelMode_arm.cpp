#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

extern "C" {
extern u8 target_021a2d24[], target_021cad24[];
extern int target_021a2c04, target_021a2be0, target_021a2b94, target_021a2c7c,
    target_021a2cc4;
extern MemberCallbackRecord target_021ef7c0[];
int target_0202da58(u8 *), target_0202a48c(u8 *, int, int),
    target_021ec65c(u8 *);
void target_02037bd4(u8 *, int, int, int, int),
    target_021e63c8(u8 *, MemberCallbackRecord, int),
    target_0202a478(u8 *, int, int, int), target_020401b0(u8 *);
}
extern "C" int target_021ec6a8(u8 *);
struct Flags {
  u8 active : 1, flip : 1, other : 6;
};
extern "C" {
void target_021eae70(u8 *, int), target_0200f274(u8 *, int),
    target_0204263c(u8 *);
}
struct PanelScene {
  u8 used[0x2dc53];
  Flags flags;
};

extern "C" void ov002_021e2ff4_usa_ToggleMenuPanelMode(u8 *scene, int mode) {
  target_02037bd4(scene, mode, 0, ((Flags *)(scene + 0x2dc53))->flip ? 3 : 1,
                  0);
  ((Flags *)(scene + 0x2dc53))->flip = !((Flags *)(scene + 0x2dc53))->flip;
  if (target_021a2c04 == 0) {
    target_021eae70(scene, 0);
    scene[0x2dc52] |= 32;
    scene[0x2dc52] &= ~64;
  }
  ((Flags *)(scene + 0x2dc53))->active = 1;
  target_0200f274(scene + 0xfebc, 1);
  MemberCallbackRecord p = target_021ef7c0[103];
  p.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xff70) = p;
  target_0204263c(scene + 0x12854);
}
