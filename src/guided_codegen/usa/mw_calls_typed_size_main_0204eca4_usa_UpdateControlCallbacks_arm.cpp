/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateControlCallbacks_0204eca4 main_0204eca4_usa_UpdateControlCallbacks
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020c28d0[];
}
extern "C" void UpdateControlCallbacks_0204eca4(u8 *editor,
                                                         u8 *control) {
  *(MemberCallbackRecord *)(control + 0xb4) = gNoCallback;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_020c28d0 + 0x30);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x94) = callback;
  }
  *(int *)(editor + 0xc05c) = -1;
}
