/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartEventScript main_0204eca4_usa_UpdateControlCallbacks
#define gEventSceneCallbacks target_020c28d0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern u8 gEventSceneCallbacks[];
}
extern "C" void RestartEventScript(u8 *editor,
                                                         u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = gNoCallback;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gEventSceneCallbacks + 0x30);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x94) = callback;
  }
  *(int *)(editor + 0xc05c) = -1;
}
