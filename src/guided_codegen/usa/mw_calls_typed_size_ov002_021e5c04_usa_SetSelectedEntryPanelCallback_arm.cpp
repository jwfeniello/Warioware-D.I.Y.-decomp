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
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void target_0200ea20(u8 *, int), target_02042710(u8 *),
    target_021eae70(u8 *, int);
}

extern "C" void ov002_021e5c04_usa_SetSelectedEntryPanelCallback(u8 *scene,
                                                                 int selected) {
  *(MemberCallbackRecord *)(scene + 0xff18) = target_020bfc00;
  *(MemberCallbackRecord *)(scene + 0xff70) = target_020bfc00;
  target_0200ea20(scene + 0x12854, 1);
  target_02042710(scene + 0x12854);
  MemberCallbackRecord first;
  MemberCallbackRecord second;
  MemberCallbackRecord callback;
  if (selected) {
    first = target_021ef7c0[29];
    first.encodedThisAdjustment -= 112;
    callback = first;
  } else {
    second = target_021ef7c0[67];
    second.encodedThisAdjustment -= 112;
    callback = second;
  }
  *(MemberCallbackRecord *)(scene + 0x12b08) = callback;
  target_021eae70(scene, 0);
  scene[0x2dc52] |= 32;
  scene[0x2dc52] &= ~64;
}
