#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ef7c0[];
extern int target_021a2c60, target_021a2be0;
extern u8 target_021a2b67, target_021efff0[], target_021ed51c[],
    target_021ed55c[], target_021f0030[];
void target_021e9a6c(u8 *, u8 *, u8 *), target_0200f67c(u8 *, int),
    target_0200f5e0(u8 *, int), target_0200f610(u8 *, int),
    target_0200ea20(u8 *, int), target_0200ee2c(u8 *, int),
    target_021e9ab0(u8 *, u8 *, int, MemberCallbackRecord);
}
extern "C" {
extern int target_021a2c04;
extern u8 target_021f064c[], target_021f068c[], target_021f0070[],
    target_021f00b0[], target_021a5d24[], target_021a2d24[];
int target_021ec6a8(u8 *), target_0202da58(u8 *);
void target_02011960(u8 *, int, int), target_0200e47c(u8 *),
    target_0200e4a4(u8 *);
}

extern "C" void ov002_021e9fe4_usa_SetMenuSecondaryActionButtons(
    u8 *scene, int active, int mode, MemberCallbackRecord callback) {
  if (active) {
    switch (mode) {
    case 4:
      target_021e9a6c(scene, scene + 68652, target_021f064c);
      target_021e9a6c(scene, scene + 69020, target_021f068c);
      target_0200ea20(scene + 68652,
                      target_021a2c60 == 0 && target_021a2be0 == 0);
      target_0200ea20(scene + 69020, target_021ec6a8(scene));
      {
        MemberCallbackRecord cb = target_021ef7c0[40];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[14];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69128) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[38];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[4];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      target_02011960(scene + 0x10f0c, target_021a2c04, 0);
      break;
    case 5:
      target_0200ea20(scene + 69020, 0);
      target_0200ea20(scene + 68652, 0);
      {
        MemberCallbackRecord cb = target_021ef7c0[89];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[12];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[34];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      target_02011960(scene + 0x10f0c, 0, 0);
      break;
    case 7:
      target_021e9a6c(scene, scene + 68652, target_021f0070);
      target_021e9a6c(scene, scene + 69020, target_021f00b0);
      target_0200ea20(scene + 68652, 1);
      target_0200ea20(scene + 69020, 1);
      {
        MemberCallbackRecord cb = target_021ef7c0[33];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68760) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[80];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69128) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[32];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 68392) = cb;
      }
      {
        MemberCallbackRecord cb = target_021ef7c0[31];
        cb.encodedThisAdjustment -= 112;
        *(MemberCallbackRecord *)(scene + 69496) = cb;
      }
      target_02011960(scene + 0x10f0c, 0, 0);
      break;
    }
  }
  target_021e9ab0(scene, scene + 0x109e4, active, callback);
  u8 *p = target_021a5d24;
  if ((int)p && target_0202da58(p)) {
    target_0200e47c(scene + 68652);
    target_0200e47c(scene + 69020);
    target_0200e47c(scene + 69388);
  } else {
    target_0200e4a4(scene + 68652);
    target_0200e4a4(scene + 69020);
    target_0200e4a4(scene + 69388);
  }
}
