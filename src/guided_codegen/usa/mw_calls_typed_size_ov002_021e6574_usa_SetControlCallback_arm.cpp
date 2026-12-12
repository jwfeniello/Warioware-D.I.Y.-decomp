/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlCallback_021e6574 ov002_021e6574_usa_SetControlCallback
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_021ef7c0[];
}
extern "C" void SetControlCallback_021e6574(u8 *editor) {
  *(int *)(editor + 0x2dc74) = 10;
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ef7c0 + 0x438);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x110d8) = callback;
  }
}
