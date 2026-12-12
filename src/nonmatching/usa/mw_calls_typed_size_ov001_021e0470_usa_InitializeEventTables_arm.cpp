/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov001_021e0470 ov001_021e0470_usa_InitializeEventTables
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback target_021e0580[];
extern Callback target_021e0994[];
extern Callback target_021e0c94[];
}

extern "C" void __sinit_ov001_021e0470() {
  Callback action0 = target_021e0580[5];
  action0.encodedThisAdjustment += -112;
  target_021e0994[3] = action0;
  Callback action1 = target_021e0580[1];
  action1.encodedThisAdjustment += -112;
  target_021e0994[11] = action1;
  Callback action2 = target_021e0580[9];
  action2.encodedThisAdjustment += -112;
  target_021e0c94[3] = action2;
  Callback action3 = target_021e0580[15];
  action3.encodedThisAdjustment += -112;
  target_021e0c94[11] = action3;
  Callback action4 = target_021e0580[3];
  action4.encodedThisAdjustment += -112;
  target_021e0c94[19] = action4;
  Callback action5 = target_021e0580[16];
  action5.encodedThisAdjustment += -112;
  target_021e0c94[27] = action5;
  Callback action6 = target_021e0580[17];
  action6.encodedThisAdjustment += -112;
  target_021e0c94[35] = action6;
}