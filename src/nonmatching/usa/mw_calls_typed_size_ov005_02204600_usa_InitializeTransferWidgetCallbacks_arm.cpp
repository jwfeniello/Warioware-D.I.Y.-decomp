#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00[];
extern MemberCallbackRecord target_02204fa0[];
extern MemberCallbackRecord target_02205fa0[];
extern MemberCallbackRecord target_02206794[];
extern MemberCallbackRecord target_022067d4[];
extern MemberCallbackRecord target_02206814[];
extern MemberCallbackRecord target_02206854[];
extern MemberCallbackRecord target_02206894[];
extern MemberCallbackRecord target_02206928[];
extern MemberCallbackRecord target_022069a8[];
extern MemberCallbackRecord target_02206a28[];
extern MemberCallbackRecord target_02206c38[];
extern MemberCallbackRecord target_02206cf8[];
extern MemberCallbackRecord target_02206db8[];
extern MemberCallbackRecord target_02207070[];
extern MemberCallbackRecord target_02207630[];
extern MemberCallbackRecord target_02207c30[];
}
static inline MemberCallbackRecord adjustAction(MemberCallbackRecord action) {
  action.encodedThisAdjustment -= 112;
  return action;
}

extern "C" void ov005_02204600_usa_InitializeTransferWidgetCallbacks() {
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 88) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 152) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206928 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206928 + 88) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206cf8 + 24) = target_020bfc00[0];
  {
    MemberCallbackRecord action6 = target_02204fa0[132];
    action6.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206cf8 + 88) = action6;
  }
  {
    MemberCallbackRecord action7 = target_02204fa0[119];
    action7.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206cf8 + 152) = action7;
  }
  {
    MemberCallbackRecord action8 = target_02204fa0[267];
    action8.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 24) = action8;
  }
  {
    MemberCallbackRecord action9 = target_02204fa0[453];
    action9.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 88) = action9;
  }
  {
    MemberCallbackRecord action10 = target_02204fa0[53];
    action10.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 152) = action10;
  }
  {
    MemberCallbackRecord action11 = target_02204fa0[64];
    action11.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 216) = action11;
  }
  {
    MemberCallbackRecord action12 = target_02204fa0[130];
    action12.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 280) = action12;
  }
  {
    MemberCallbackRecord action13 = target_02204fa0[27];
    action13.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 344) = action13;
  }
  {
    MemberCallbackRecord action14 = target_02204fa0[16];
    action14.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 408) = action14;
  }
  {
    MemberCallbackRecord action15 = target_02204fa0[54];
    action15.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 472) = action15;
  }
  {
    MemberCallbackRecord action16 = target_02204fa0[59];
    action16.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 536) = action16;
  }
  {
    MemberCallbackRecord action17 = target_02205fa0[121];
    action17.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 600) = action17;
  }
  {
    MemberCallbackRecord action18 = target_02204fa0[284];
    action18.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 664) = action18;
  }
  {
    MemberCallbackRecord action19 = target_02204fa0[275];
    action19.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 728) = action19;
  }
  {
    MemberCallbackRecord action20 = target_02204fa0[75];
    action20.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 792) = action20;
  }
  {
    MemberCallbackRecord action21 = target_02204fa0[51];
    action21.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 856) = action21;
  }
  {
    MemberCallbackRecord action22 = target_02204fa0[60];
    action22.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 920) = action22;
  }
  {
    MemberCallbackRecord action23 = target_02204fa0[17];
    action23.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 984) = action23;
  }
  {
    MemberCallbackRecord action24 = target_02204fa0[103];
    action24.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1048) = action24;
  }
  {
    MemberCallbackRecord action25 = target_02204fa0[292];
    action25.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1112) = action25;
  }
  {
    MemberCallbackRecord action26 = target_02204fa0[274];
    action26.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1176) = action26;
  }
  {
    MemberCallbackRecord action27 = target_02204fa0[70];
    action27.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1240) = action27;
  }
  {
    MemberCallbackRecord action28 = target_02205fa0[144];
    action28.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1304) = action28;
  }
  {
    MemberCallbackRecord action29 = target_02204fa0[329];
    action29.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1368) = action29;
  }
  {
    MemberCallbackRecord action30 = target_02205fa0[65];
    action30.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207070 + 1432) = action30;
  }
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 88) = target_020bfc00[0];
  {
    MemberCallbackRecord action33 = target_02204fa0[200];
    action33.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 152) = action33;
  }
  {
    MemberCallbackRecord action34 = target_02204fa0[371];
    action34.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 216) = action34;
  }
  {
    MemberCallbackRecord action35 = target_02204fa0[20];
    action35.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 280) = action35;
  }
  {
    MemberCallbackRecord action36 = target_02204fa0[454];
    action36.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 344) = action36;
  }
  {
    MemberCallbackRecord action37 = target_02204fa0[268];
    action37.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 408) = action37;
  }
  {
    MemberCallbackRecord action38 = target_02204fa0[325];
    action38.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 472) = action38;
  }
  {
    MemberCallbackRecord action39 = target_02204fa0[4];
    action39.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 536) = action39;
  }
  {
    MemberCallbackRecord action40 = target_02204fa0[13];
    action40.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 600) = action40;
  }
  {
    MemberCallbackRecord action41 = target_02204fa0[104];
    action41.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 664) = action41;
  }
  {
    MemberCallbackRecord action42 = target_02204fa0[273];
    action42.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 728) = action42;
  }
  {
    MemberCallbackRecord action43 = target_02204fa0[67];
    action43.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 792) = action43;
  }
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 856) = target_020bfc00[0];
  {
    MemberCallbackRecord action45 = target_02204fa0[98];
    action45.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 920) = action45;
  }
  {
    MemberCallbackRecord action46 = target_02204fa0[95];
    action46.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 984) = action46;
  }
  {
    MemberCallbackRecord action47 = target_02204fa0[321];
    action47.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1048) = action47;
  }
  {
    MemberCallbackRecord action48 = target_02205fa0[107];
    action48.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1112) = action48;
  }
  {
    MemberCallbackRecord action49 = target_02204fa0[270];
    action49.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1176) = action49;
  }
  {
    MemberCallbackRecord action50 = target_02204fa0[96];
    action50.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1240) = action50;
  }
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1304) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1368) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1432) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1496) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1560) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1624) = target_020bfc00[0];
  {
    MemberCallbackRecord action57 = target_02204fa0[272];
    action57.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_022069a8 + 24) = action57;
  }
  {
    MemberCallbackRecord action58 = target_02204fa0[97];
    action58.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_022069a8 + 88) = action58;
  }
  {
    MemberCallbackRecord action59 = target_02204fa0[264];
    action59.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206a28 + 24) = action59;
  }
  {
    MemberCallbackRecord action60 = target_02204fa0[93];
    action60.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206a28 + 88) = action60;
  }
  *(MemberCallbackRecord *)((u8 *)target_02206814 + 24) = target_020bfc00[0];
  {
    MemberCallbackRecord action62 = target_02204fa0[120];
    action62.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206794 + 24) = action62;
  }
  {
    MemberCallbackRecord action63 = target_02204fa0[316];
    action63.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_022067d4 + 24) = action63;
  }
  {
    MemberCallbackRecord action64 = target_02204fa0[261];
    action64.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206db8 + 24) = action64;
  }
  {
    MemberCallbackRecord action65 = target_02204fa0[94];
    action65.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206db8 + 88) = action65;
  }
  {
    MemberCallbackRecord action66 = target_02204fa0[77];
    action66.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206db8 + 152) = action66;
  }
  {
    MemberCallbackRecord action67 = target_02204fa0[99];
    action67.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 24) = action67;
  }
  {
    MemberCallbackRecord action68 = target_02204fa0[72];
    action68.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 88) = action68;
  }
  {
    MemberCallbackRecord action69 = target_02204fa0[78];
    action69.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 152) = action69;
  }
  {
    MemberCallbackRecord action70 = target_02204fa0[92];
    action70.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 216) = action70;
  }
  {
    MemberCallbackRecord action71 = target_02204fa0[309];
    action71.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 280) = action71;
  }
  {
    MemberCallbackRecord action72 = target_02204fa0[183];
    action72.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 344) = action72;
  }
  {
    MemberCallbackRecord action73 = target_02205fa0[123];
    action73.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 408) = action73;
  }
  {
    MemberCallbackRecord action74 = target_02204fa0[107];
    action74.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 472) = action74;
  }
  {
    MemberCallbackRecord action75 = target_02204fa0[79];
    action75.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 536) = action75;
  }
  *(MemberCallbackRecord *)((u8 *)target_02207630 + 600) = target_020bfc00[0];
  {
    MemberCallbackRecord action77 = target_02204fa0[82];
    action77.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 664) = action77;
  }
  {
    MemberCallbackRecord action78 = target_02204fa0[61];
    action78.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 728) = action78;
  }
  {
    MemberCallbackRecord action79 = target_02204fa0[278];
    action79.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 792) = action79;
  }
  {
    MemberCallbackRecord action80 = target_02204fa0[114];
    action80.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 856) = action80;
  }
  {
    MemberCallbackRecord action81 = target_02204fa0[455];
    action81.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 920) = action81;
  }
  {
    MemberCallbackRecord action82 = target_02204fa0[7];
    action82.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 984) = action82;
  }
  {
    MemberCallbackRecord action83 = target_02204fa0[14];
    action83.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1048) = action83;
  }
  {
    MemberCallbackRecord action84 = target_02205fa0[145];
    action84.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1112) = action84;
  }
  {
    MemberCallbackRecord action85 = target_02204fa0[184];
    action85.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1176) = action85;
  }
  {
    MemberCallbackRecord action86 = target_02204fa0[68];
    action86.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1240) = action86;
  }
  {
    MemberCallbackRecord action87 = target_02204fa0[71];
    action87.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1304) = action87;
  }
  {
    MemberCallbackRecord action88 = target_02204fa0[295];
    action88.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1368) = action88;
  }
  {
    MemberCallbackRecord action89 = target_02204fa0[65];
    action89.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1432) = action89;
  }
  {
    MemberCallbackRecord action90 = target_02204fa0[279];
    action90.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02207630 + 1496) = action90;
  }
  {
    MemberCallbackRecord action91 = target_02204fa0[299];
    action91.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206854 + 24) = action91;
  }
  {
    MemberCallbackRecord action92 = target_02204fa0[298];
    action92.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_02206894 + 24) = action92;
  }
}