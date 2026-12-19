/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov006_021e15ec ov006_021e15ec_usa_InitializeProfileEventCallbacks
#define gFactorySteps target_021e17a0
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" Callback gFactorySteps[];
extern "C" Callback target_021e1a2c[];
extern "C" Callback target_021e1aec[];
extern "C" Callback target_021e1da4[];
extern "C" Callback target_021e1ea4[];
/* A handler with `adjustment` added to its `this` offset. */
static inline Callback adjustCallback(Callback cb, int adjustment) {
  cb.encodedThisAdjustment += adjustment;
  return cb;
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the profile menu's buttons in their layout records. They are members of
 * the scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov006_021e15ec() {
  target_021e1a2c[3] = adjustCallback(gFactorySteps[24], -112);
  target_021e1a2c[11] = adjustCallback(gFactorySteps[14], -112);
  target_021e1ea4[3] = adjustCallback(gFactorySteps[16], -112);
  target_021e1ea4[11] = adjustCallback(gFactorySteps[7], -112);
  target_021e1ea4[19] = adjustCallback(gFactorySteps[19], -112);
  target_021e1ea4[27] = adjustCallback(gFactorySteps[1], -112);
  target_021e1ea4[35] = adjustCallback(gFactorySteps[26], -112);
  target_021e1ea4[43] = adjustCallback(gFactorySteps[23], -112);
  target_021e1da4[3] = adjustCallback(gFactorySteps[21], -112);
  target_021e1da4[11] = adjustCallback(gFactorySteps[4], -112);
  target_021e1da4[19] = adjustCallback(gFactorySteps[6], -112);
  target_021e1da4[27] = adjustCallback(gFactorySteps[9], -112);
  target_021e1aec[3] = adjustCallback(gFactorySteps[22], -112);
}