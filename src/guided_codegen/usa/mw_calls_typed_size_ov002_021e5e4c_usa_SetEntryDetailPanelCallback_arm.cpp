#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 unused : 4, pending : 1, open : 1, transition : 1, locked : 1;
};
struct Mode {
  u8 active : 1, flip : 1, unused : 6;
};
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_021ef7c0[];
extern int target_020c94f4[], target_020c0b64;
extern u8 target_021a2d24[];
void target_021eafa8(u8 *, int), target_0200ea20(u8 *, int),
    target_02042710(u8 *), target_021e73a0(u8 *),
    target_02041490(u8 *, u8 *, void *, int), target_02041bbc(u8 *, int),
    target_02042694(u8 *), target_021eae70(u8 *, int);
}

extern "C" void ov002_021e5e4c_usa_SetEntryDetailPanelCallback(u8 *scene,
                                                               int selected) {
  MemberCallbackRecord a, b, a2, b2, callback, pos2;
  if (((Flags *)(scene + 0x2dc52))->open) {
    if (((Flags *)(scene + 0x2dc52))->locked)
      target_021eafa8(scene, 0);
    else
      *(MemberCallbackRecord *)(scene + 0x1620c) = target_020bfc00;
    if (selected) {
      a = target_021ef7c0[150];
      a.encodedThisAdjustment -= 112;
      callback = a;
    } else {
      b = target_021ef7c0[65];
      b.encodedThisAdjustment -= 112;
      callback = b;
    }
    *(MemberCallbackRecord *)(scene + 0x1739c) = callback;
  } else {
    target_0200ea20(scene + 0x170e8, 1);
    target_02042710(scene + 0x170e8);
    if (selected) {
      a2 = target_021ef7c0[64];
      a2.encodedThisAdjustment -= 112;
      pos2 = a2;
    } else {
      b2 = target_021ef7c0[63];
      b2.encodedThisAdjustment -= 112;
      pos2 = b2;
    }
    *(MemberCallbackRecord *)(scene + 0x1739c) = pos2;
    target_021eafa8(scene, 0);
    scene[0x2dc52] |= 32;
    scene[0x2dc52] &= ~64;
  }
}
