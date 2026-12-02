#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern MemberCallbackRecord target_02205fa0[];
int target_021e4e54(u8 *);
}
extern "C" void ov005_021e4fd8_usa_ResetSceneCallbacks(u8 *scene) {
  if (!target_021e4e54(scene)) {
    MemberCallbackRecord callback = target_02205fa0[42];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x158) = callback;
    *(MemberCallbackRecord *)(scene + 0x2588) = target_020bfc00;
  }
}
