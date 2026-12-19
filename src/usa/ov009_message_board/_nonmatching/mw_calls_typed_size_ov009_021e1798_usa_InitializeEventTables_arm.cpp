/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov009_021e1798 ov009_021e1798_usa_InitializeEventTables
#define gBoardHandlers target_021e1b80
#define __sinit_ov009_021e1798_data_021e336c target_021e336c
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback gBoardHandlers[];
extern Callback target_021e1d2c[];
extern Callback target_021e206c[];
extern Callback __sinit_ov009_021e1798_data_021e336c[];
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the message board's buttons in their layout records. They are members of
 * the scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov009_021e1798() {
  Callback action0 = gBoardHandlers[17];
  action0.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[131] = action0;
  Callback action1 = gBoardHandlers[30];
  action1.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[139] = action1;
  Callback action2 = gBoardHandlers[11];
  action2.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[147] = action2;
  Callback action3 = gBoardHandlers[7];
  action3.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[155] = action3;
  Callback action4 = gBoardHandlers[33];
  action4.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[163] = action4;
  Callback action5 = gBoardHandlers[32];
  action5.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[171] = action5;
  Callback action6 = gBoardHandlers[31];
  action6.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[179] = action6;
  Callback action7 = gBoardHandlers[15];
  action7.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[187] = action7;
  Callback action8 = gBoardHandlers[13];
  action8.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[195] = action8;
  Callback action9 = gBoardHandlers[34];
  action9.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[203] = action9;
  Callback action10 = gBoardHandlers[10];
  action10.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[211] = action10;
  Callback action11 = gBoardHandlers[14];
  action11.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[219] = action11;
  Callback action12 = gBoardHandlers[16];
  action12.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[227] = action12;
  Callback action13 = gBoardHandlers[9];
  action13.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[235] = action13;
  Callback action14 = gBoardHandlers[8];
  action14.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[243] = action14;
  Callback action15 = gBoardHandlers[3];
  action15.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[251] = action15;
  Callback action16 = gBoardHandlers[12];
  action16.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[259] = action16;
  Callback action17 = gBoardHandlers[6];
  action17.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[267] = action17;
  Callback action18 = gBoardHandlers[4];
  action18.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[275] = action18;
  Callback action19 = gBoardHandlers[5];
  action19.encodedThisAdjustment += -112;
  __sinit_ov009_021e1798_data_021e336c[283] = action19;
  Callback action20 = gBoardHandlers[18];
  action20.encodedThisAdjustment += -112;
  target_021e1d2c[3] = action20;
  Callback action21 = gBoardHandlers[1];
  action21.encodedThisAdjustment += -112;
  target_021e206c[3] = action21;
  Callback action22 = gBoardHandlers[0];
  action22.encodedThisAdjustment += -112;
  target_021e206c[11] = action22;
  Callback action23 = gBoardHandlers[44];
  action23.encodedThisAdjustment += -112;
  target_021e206c[19] = action23;
  Callback action24 = gBoardHandlers[43];
  action24.encodedThisAdjustment += -112;
  target_021e206c[27] = action24;
  Callback action25 = gBoardHandlers[42];
  action25.encodedThisAdjustment += -112;
  target_021e206c[35] = action25;
  Callback action26 = gBoardHandlers[41];
  action26.encodedThisAdjustment += -112;
  target_021e206c[43] = action26;
  Callback action27 = gBoardHandlers[40];
  action27.encodedThisAdjustment += -112;
  target_021e206c[51] = action27;
  Callback action28 = gBoardHandlers[39];
  action28.encodedThisAdjustment += -112;
  target_021e206c[59] = action28;
  Callback action29 = gBoardHandlers[38];
  action29.encodedThisAdjustment += -112;
  target_021e206c[67] = action29;
  Callback action30 = gBoardHandlers[37];
  action30.encodedThisAdjustment += -112;
  target_021e206c[75] = action30;
  Callback action31 = gBoardHandlers[36];
  action31.encodedThisAdjustment += -112;
  target_021e206c[83] = action31;
  Callback action32 = gBoardHandlers[35];
  action32.encodedThisAdjustment += -112;
  target_021e206c[91] = action32;
}