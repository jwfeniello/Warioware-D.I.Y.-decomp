/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov006_021e15ec ov006_021e15ec_usa_InitializeProfileEventCallbacks
#define GetRuleFrameEntry target_021e1a2c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" Callback target_021e17a0[];
extern "C" Callback GetRuleFrameEntry[];
extern "C" Callback target_021e1aec[];
extern "C" Callback target_021e1da4[];
extern "C" Callback target_021e1ea4[];
static inline Callback adjustCallback(Callback cb, int adjustment) {
  cb.encodedThisAdjustment += adjustment;
  return cb;
}

extern "C" void __sinit_ov006_021e15ec() {
  GetRuleFrameEntry[3] = adjustCallback(target_021e17a0[24], -112);
  GetRuleFrameEntry[11] = adjustCallback(target_021e17a0[14], -112);
  target_021e1ea4[3] = adjustCallback(target_021e17a0[16], -112);
  target_021e1ea4[11] = adjustCallback(target_021e17a0[7], -112);
  target_021e1ea4[19] = adjustCallback(target_021e17a0[19], -112);
  target_021e1ea4[27] = adjustCallback(target_021e17a0[1], -112);
  target_021e1ea4[35] = adjustCallback(target_021e17a0[26], -112);
  target_021e1ea4[43] = adjustCallback(target_021e17a0[23], -112);
  target_021e1da4[3] = adjustCallback(target_021e17a0[21], -112);
  target_021e1da4[11] = adjustCallback(target_021e17a0[4], -112);
  target_021e1da4[19] = adjustCallback(target_021e17a0[6], -112);
  target_021e1da4[27] = adjustCallback(target_021e17a0[9], -112);
  target_021e1aec[3] = adjustCallback(target_021e17a0[22], -112);
}