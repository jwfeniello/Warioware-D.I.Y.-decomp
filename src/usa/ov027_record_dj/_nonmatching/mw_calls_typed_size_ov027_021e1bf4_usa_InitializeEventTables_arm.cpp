/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov027_021e1bf4 ov027_021e1bf4_usa_InitializeEventTables
#define gRecordDjCallbacks target_021e2180
#define gRecordDjPatternLayout target_021e2d68
#define gRecordDjPadLayout target_021e2968
#define gRecordDjControlLayout target_021e3368
#define gRecordDjTrackLayout target_021e26e8
#define gRecordDjEffectLayout target_021e2828
#define gRecordDjExitLayout target_021e23a8
/* NAMES END */
#include "generated/member_callback.h"
typedef MemberCallbackRecord Callback;
extern "C" {
extern Callback gRecordDjCallbacks[];
extern Callback gRecordDjExitLayout[];
extern Callback gRecordDjTrackLayout[];
extern Callback gRecordDjEffectLayout[];
extern Callback gRecordDjPadLayout[];
extern Callback gRecordDjPatternLayout[];
extern Callback gRecordDjControlLayout[];
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the record DJ's buttons in their layout records. They are members of the
 * scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov027_021e1bf4() {
  Callback action0 = gRecordDjCallbacks[38];
  action0.encodedThisAdjustment += -112;
  gRecordDjExitLayout[3] = action0;
  Callback action1 = gRecordDjCallbacks[7];
  action1.encodedThisAdjustment += -112;
  gRecordDjControlLayout[3] = action1;
  Callback action2 = gRecordDjCallbacks[37];
  action2.encodedThisAdjustment += -112;
  gRecordDjControlLayout[11] = action2;
  Callback action3 = gRecordDjCallbacks[9];
  action3.encodedThisAdjustment += -112;
  gRecordDjControlLayout[43] = action3;
  Callback action4 = gRecordDjCallbacks[35];
  action4.encodedThisAdjustment += -112;
  gRecordDjControlLayout[51] = action4;
  Callback action5 = gRecordDjCallbacks[16];
  action5.encodedThisAdjustment += -112;
  gRecordDjControlLayout[59] = action5;
  Callback action6 = gRecordDjCallbacks[33];
  action6.encodedThisAdjustment += -112;
  gRecordDjControlLayout[67] = action6;
  Callback action7 = gRecordDjCallbacks[50];
  action7.encodedThisAdjustment += -112;
  gRecordDjTrackLayout[3] = action7;
  Callback action8 = gRecordDjCallbacks[49];
  action8.encodedThisAdjustment += -112;
  gRecordDjTrackLayout[11] = action8;
  Callback action9 = gRecordDjCallbacks[48];
  action9.encodedThisAdjustment += -112;
  gRecordDjTrackLayout[19] = action9;
  Callback action10 = gRecordDjCallbacks[47];
  action10.encodedThisAdjustment += -112;
  gRecordDjTrackLayout[27] = action10;
  Callback action11 = gRecordDjCallbacks[22];
  action11.encodedThisAdjustment += -112;
  gRecordDjTrackLayout[35] = action11;
  Callback action12 = gRecordDjCallbacks[34];
  action12.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[3] = action12;
  Callback action13 = gRecordDjCallbacks[15];
  action13.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[11] = action13;
  Callback action14 = gRecordDjCallbacks[13];
  action14.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[19] = action14;
  Callback action15 = gRecordDjCallbacks[3];
  action15.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[27] = action15;
  Callback action16 = gRecordDjCallbacks[32];
  action16.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[35] = action16;
  Callback action17 = gRecordDjCallbacks[14];
  action17.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[43] = action17;
  Callback action18 = gRecordDjCallbacks[4];
  action18.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[51] = action18;
  Callback action19 = gRecordDjCallbacks[11];
  action19.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[59] = action19;
  Callback action20 = gRecordDjCallbacks[0];
  action20.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[67] = action20;
  Callback action21 = gRecordDjCallbacks[2];
  action21.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[75] = action21;
  Callback action22 = gRecordDjCallbacks[39];
  action22.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[83] = action22;
  Callback action23 = gRecordDjCallbacks[44];
  action23.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[91] = action23;
  Callback action24 = gRecordDjCallbacks[1];
  action24.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[99] = action24;
  Callback action25 = gRecordDjCallbacks[29];
  action25.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[107] = action25;
  Callback action26 = gRecordDjCallbacks[46];
  action26.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[115] = action26;
  Callback action27 = gRecordDjCallbacks[60];
  action27.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[123] = action27;
  Callback action28 = gRecordDjCallbacks[59];
  action28.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[131] = action28;
  Callback action29 = gRecordDjCallbacks[58];
  action29.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[139] = action29;
  Callback action30 = gRecordDjCallbacks[57];
  action30.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[147] = action30;
  Callback action31 = gRecordDjCallbacks[56];
  action31.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[155] = action31;
  Callback action32 = gRecordDjCallbacks[55];
  action32.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[163] = action32;
  Callback action33 = gRecordDjCallbacks[54];
  action33.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[171] = action33;
  Callback action34 = gRecordDjCallbacks[53];
  action34.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[179] = action34;
  Callback action35 = gRecordDjCallbacks[52];
  action35.encodedThisAdjustment += -112;
  gRecordDjPatternLayout[187] = action35;
  Callback action36 = gRecordDjCallbacks[21];
  action36.encodedThisAdjustment += -112;
  gRecordDjEffectLayout[3] = action36;
  Callback action37 = gRecordDjCallbacks[43];
  action37.encodedThisAdjustment += -112;
  gRecordDjEffectLayout[11] = action37;
  Callback action38 = gRecordDjCallbacks[42];
  action38.encodedThisAdjustment += -112;
  gRecordDjEffectLayout[19] = action38;
  Callback action39 = gRecordDjCallbacks[41];
  action39.encodedThisAdjustment += -112;
  gRecordDjEffectLayout[27] = action39;
  Callback action40 = gRecordDjCallbacks[40];
  action40.encodedThisAdjustment += -112;
  gRecordDjEffectLayout[35] = action40;
  Callback action41 = gRecordDjCallbacks[18];
  action41.encodedThisAdjustment += -112;
  gRecordDjPadLayout[3] = action41;
  Callback action42 = gRecordDjCallbacks[25];
  action42.encodedThisAdjustment += -112;
  gRecordDjPadLayout[11] = action42;
  Callback action43 = gRecordDjCallbacks[6];
  action43.encodedThisAdjustment += -112;
  gRecordDjPadLayout[19] = action43;
  Callback action44 = gRecordDjCallbacks[36];
  action44.encodedThisAdjustment += -112;
  gRecordDjPadLayout[27] = action44;
  Callback action45 = gRecordDjCallbacks[5];
  action45.encodedThisAdjustment += -112;
  gRecordDjPadLayout[67] = action45;
  Callback action46 = gRecordDjCallbacks[17];
  action46.encodedThisAdjustment += -112;
  gRecordDjPadLayout[75] = action46;
}