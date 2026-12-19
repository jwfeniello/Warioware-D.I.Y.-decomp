/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov008_021e52c8 ov008_021e52c8_usa_InitializeEventTables
#define gMakerMaticCallbacks target_021e5540
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback gMakerMaticCallbacks[];
extern Callback target_021e5b64[];
extern Callback target_021e5c64[];
extern Callback target_021e5da4[];
extern Callback target_021e6064[];
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the MakerMatic's buttons in their layout records. They are members of the
 * scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov008_021e52c8() {
  Callback action0 = gMakerMaticCallbacks[41];
  action0.encodedThisAdjustment += -112;
  target_021e5da4[3] = action0;
  Callback action1 = gMakerMaticCallbacks[19];
  action1.encodedThisAdjustment += -112;
  target_021e5da4[11] = action1;
  Callback action2 = gMakerMaticCallbacks[36];
  action2.encodedThisAdjustment += -112;
  target_021e5da4[19] = action2;
  Callback action3 = gMakerMaticCallbacks[37];
  action3.encodedThisAdjustment += -112;
  target_021e5da4[67] = action3;
  Callback action4 = gMakerMaticCallbacks[35];
  action4.encodedThisAdjustment += -112;
  target_021e5da4[75] = action4;
  Callback action5 = gMakerMaticCallbacks[18];
  action5.encodedThisAdjustment += -112;
  target_021e5da4[83] = action5;
  Callback action6 = gMakerMaticCallbacks[44];
  action6.encodedThisAdjustment += -112;
  target_021e6064[3] = action6;
  Callback action7 = gMakerMaticCallbacks[7];
  action7.encodedThisAdjustment += -112;
  target_021e6064[11] = action7;
  Callback action8 = gMakerMaticCallbacks[16];
  action8.encodedThisAdjustment += -112;
  target_021e6064[19] = action8;
  Callback action9 = gMakerMaticCallbacks[45];
  action9.encodedThisAdjustment += -112;
  target_021e6064[27] = action9;
  Callback action10 = gMakerMaticCallbacks[8];
  action10.encodedThisAdjustment += -112;
  target_021e6064[35] = action10;
  Callback action11 = gMakerMaticCallbacks[21];
  action11.encodedThisAdjustment += -112;
  target_021e6064[43] = action11;
  Callback action12 = gMakerMaticCallbacks[23];
  action12.encodedThisAdjustment += -112;
  target_021e6064[51] = action12;
  Callback action13 = gMakerMaticCallbacks[12];
  action13.encodedThisAdjustment += -112;
  target_021e6064[59] = action13;
  Callback action14 = gMakerMaticCallbacks[2];
  action14.encodedThisAdjustment += -112;
  target_021e6064[91] = action14;
  Callback action15 = gMakerMaticCallbacks[9];
  action15.encodedThisAdjustment += -112;
  target_021e6064[99] = action15;
  Callback action16 = gMakerMaticCallbacks[6];
  action16.encodedThisAdjustment += -112;
  target_021e5c64[3] = action16;
  Callback action17 = gMakerMaticCallbacks[1];
  action17.encodedThisAdjustment += -112;
  target_021e5c64[11] = action17;
  Callback action18 = gMakerMaticCallbacks[0];
  action18.encodedThisAdjustment += -112;
  target_021e5b64[3] = action18;
  Callback action19 = gMakerMaticCallbacks[3];
  action19.encodedThisAdjustment += -112;
  target_021e5b64[11] = action19;
}