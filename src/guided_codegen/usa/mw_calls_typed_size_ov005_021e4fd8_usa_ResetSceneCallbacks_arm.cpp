/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneCallbacks ov005_021e4fd8_usa_ResetSceneCallbacks
#define gNoCallback target_020bfc00
#define HandleTransferChannelRefresh target_021e4e54
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord target_02205fa0[];
int HandleTransferChannelRefresh(u8 *);
}
extern "C" void ResetSceneCallbacks(u8 *scene) {
  if (!HandleTransferChannelRefresh(scene)) {
    MemberCallbackRecord callback = target_02205fa0[42];
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x158) = callback;
    *(MemberCallbackRecord *)(scene + 0x2588) = gNoCallback;
  }
}
