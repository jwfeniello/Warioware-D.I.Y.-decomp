/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov001_021e0470 ov001_021e0470_usa_InitializeEventTables
#define gMainMenuCallbacks target_021e0580
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback gMainMenuCallbacks[];
extern Callback target_021e0994[];
extern Callback target_021e0c94[];
}

/* Static initialiser: puts callbacks of the menu (gMainMenuCallbacks) into
 * the layout records of its buttons, as their press callbacks, with the
 * adjustment from the scene's control to the scene. */
extern "C" void __sinit_ov001_021e0470() {
  Callback action0 = gMainMenuCallbacks[5];
  action0.encodedThisAdjustment += -112;
  target_021e0994[3] = action0;
  Callback action1 = gMainMenuCallbacks[1];
  action1.encodedThisAdjustment += -112;
  target_021e0994[11] = action1;
  Callback action2 = gMainMenuCallbacks[9];
  action2.encodedThisAdjustment += -112;
  target_021e0c94[3] = action2;
  Callback action3 = gMainMenuCallbacks[15];
  action3.encodedThisAdjustment += -112;
  target_021e0c94[11] = action3;
  Callback action4 = gMainMenuCallbacks[3];
  action4.encodedThisAdjustment += -112;
  target_021e0c94[19] = action4;
  Callback action5 = gMainMenuCallbacks[16];
  action5.encodedThisAdjustment += -112;
  target_021e0c94[27] = action5;
  Callback action6 = gMainMenuCallbacks[17];
  action6.encodedThisAdjustment += -112;
  target_021e0c94[35] = action6;
}