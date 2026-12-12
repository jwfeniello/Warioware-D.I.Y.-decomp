/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlCallback_021e65b4 ov002_021e65b4_usa_SetControlCallback
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ef7c0[];
}
extern "C" void SetControlCallback_021e65b4(u8 *editor) {
  *(int *)(editor + 0x2dc74) = 10;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ef7c0 + 0x428);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x1620c) = callback;
  }
}
