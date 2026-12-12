/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov005_02204600 ov005_02204600_usa_InitializeTransferWidgetCallbacks
/* NAMES END */
#pragma always_inline on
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
static inline void setAdjusted(MemberCallbackRecord *d, const MemberCallbackRecord *a) {
  d->functionAddress = a->functionAddress;
  d->encodedThisAdjustment = a->encodedThisAdjustment - 112;
}
static inline MemberCallbackRecord adjustAction(MemberCallbackRecord action) {
  action.encodedThisAdjustment -= 112;
  return action;
}

extern "C" void __sinit_ov005_02204600() {
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 88) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206c38 + 152) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206928 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206928 + 88) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02206cf8 + 24) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206cf8 + 88), &target_02204fa0[132]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206cf8 + 152), &target_02204fa0[119]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 24), &target_02204fa0[267]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 88), &target_02204fa0[453]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 152), &target_02204fa0[53]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 216), &target_02204fa0[64]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 280), &target_02204fa0[130]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 344), &target_02204fa0[27]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 408), &target_02204fa0[16]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 472), &target_02204fa0[54]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 536), &target_02204fa0[59]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 600), &target_02205fa0[121]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 664), &target_02204fa0[284]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 728), &target_02204fa0[275]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 792), &target_02204fa0[75]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 856), &target_02204fa0[51]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 920), &target_02204fa0[60]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 984), &target_02204fa0[17]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1048), &target_02204fa0[103]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1112), &target_02204fa0[292]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1176), &target_02204fa0[274]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1240), &target_02204fa0[70]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1304), &target_02205fa0[144]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1368), &target_02204fa0[329]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207070 + 1432), &target_02205fa0[65]);
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 24) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 88) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 152), &target_02204fa0[200]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 216), &target_02204fa0[371]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 280), &target_02204fa0[20]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 344), &target_02204fa0[454]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 408), &target_02204fa0[268]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 472), &target_02204fa0[325]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 536), &target_02204fa0[4]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 600), &target_02204fa0[13]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 664), &target_02204fa0[104]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 728), &target_02204fa0[273]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 792), &target_02204fa0[67]);
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 856) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 920), &target_02204fa0[98]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 984), &target_02204fa0[95]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 1048), &target_02204fa0[321]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 1112), &target_02205fa0[107]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 1176), &target_02204fa0[270]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207c30 + 1240), &target_02204fa0[96]);
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1304) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1368) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1432) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1496) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1560) = target_020bfc00[0];
  *(MemberCallbackRecord *)((u8 *)target_02207c30 + 1624) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_022069a8 + 24), &target_02204fa0[272]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_022069a8 + 88), &target_02204fa0[97]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206a28 + 24), &target_02204fa0[264]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206a28 + 88), &target_02204fa0[93]);
  *(MemberCallbackRecord *)((u8 *)target_02206814 + 24) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206794 + 24), &target_02204fa0[120]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_022067d4 + 24), &target_02204fa0[316]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206db8 + 24), &target_02204fa0[261]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206db8 + 88), &target_02204fa0[94]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206db8 + 152), &target_02204fa0[77]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 24), &target_02204fa0[99]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 88), &target_02204fa0[72]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 152), &target_02204fa0[78]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 216), &target_02204fa0[92]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 280), &target_02204fa0[309]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 344), &target_02204fa0[183]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 408), &target_02205fa0[123]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 472), &target_02204fa0[107]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 536), &target_02204fa0[79]);
  *(MemberCallbackRecord *)((u8 *)target_02207630 + 600) = target_020bfc00[0];
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 664), &target_02204fa0[82]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 728), &target_02204fa0[61]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 792), &target_02204fa0[278]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 856), &target_02204fa0[114]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 920), &target_02204fa0[455]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 984), &target_02204fa0[7]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1048), &target_02204fa0[14]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1112), &target_02205fa0[145]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1176), &target_02204fa0[184]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1240), &target_02204fa0[68]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1304), &target_02204fa0[71]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1368), &target_02204fa0[295]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1432), &target_02204fa0[65]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02207630 + 1496), &target_02204fa0[279]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206854 + 24), &target_02204fa0[299]);
  setAdjusted((MemberCallbackRecord *)((u8 *)target_02206894 + 24), &target_02204fa0[298]);
}