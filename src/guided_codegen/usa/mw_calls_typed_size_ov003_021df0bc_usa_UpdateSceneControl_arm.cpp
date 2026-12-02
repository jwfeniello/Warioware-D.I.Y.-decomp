#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord target_021dfa00[];
void target_0200ea20(u8 *, int), target_020463c0(u8 *, int, int, int);
}
extern "C" void ov003_021df0bc_usa_UpdateSceneControl(u8 *scene, u8 *control) {
  target_0200ea20(scene + 0x3658, ((unsigned)scene[0x24b4] << 28) >> 31);
  if (((unsigned)scene[0x24b4] << 29) >> 31) {
    target_020463c0(scene + 0x4874, 2, 16, -1);
    MemberCallbackRecord callback = target_021dfa00[10];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x4928) = callback;
    *(MemberCallbackRecord *)(control + 0x5c) = target_020bfc00;
  }
}
