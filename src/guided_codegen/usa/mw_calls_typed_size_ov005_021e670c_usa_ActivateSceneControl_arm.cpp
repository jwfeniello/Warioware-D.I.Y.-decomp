#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord target_02205fa0[];
int target_021fc1d8(u8 *);
void target_021fcbf4(u8 *, int, int, int, int),
    target_02012198(u8 *, int, int, int, int),
    target_021fc004(u8 *, int, MemberCallbackRecord);
}
extern "C" void ov005_021e670c_usa_ActivateSceneControl(u8 *scene) {
  if (target_021fc1d8(scene) && scene[0x2551]) {
    target_021fcbf4(scene, 0, scene[0x25aa], *(int *)(scene + 0x25c8), -1);
    target_02012198(scene + 0x287a0, 1, 8, 1, 1);
    MemberCallbackRecord callback = target_02205fa0[1];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x28854) = callback;
    target_021fc004(scene, 0, target_020bfc00);
  }
}
