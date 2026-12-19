/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov016_021e5130 ov016_021e5130_usa_InitializeSceneWidgetCallbacks
#define gShipCallbacks target_021e53f0
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gShipCallbacks[];
extern MemberCallbackRecord target_021e58d0[];
extern MemberCallbackRecord target_021e5990[];
extern MemberCallbackRecord target_021e5c48[];
extern MemberCallbackRecord target_021e5e88[];
}

/* Static initializer of the overlay: stores the press and other handlers of
 * the ship screen's buttons in their layout records. They are members of the
 * scene (entries of its handler table), so the compiler fills them in at
 * start-up, with the adjustment of the control inside the scene. */
extern "C" void __sinit_ov016_021e5130() {
  {
    MemberCallbackRecord action0 = gShipCallbacks[19];
    action0.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e58d0 + 24) = action0;
  }
  {
    MemberCallbackRecord action1 = gShipCallbacks[24];
    action1.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e58d0 + 88) = action1;
  }
  {
    MemberCallbackRecord action2 = gShipCallbacks[55];
    action2.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e58d0 + 152) = action2;
  }
  {
    MemberCallbackRecord action3 = gShipCallbacks[18];
    action3.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 24) = action3;
  }
  {
    MemberCallbackRecord action4 = gShipCallbacks[17];
    action4.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 88) = action4;
  }
  {
    MemberCallbackRecord action5 = gShipCallbacks[20];
    action5.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 152) = action5;
  }
  {
    MemberCallbackRecord action6 = gShipCallbacks[49];
    action6.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 216) = action6;
  }
  {
    MemberCallbackRecord action7 = gShipCallbacks[50];
    action7.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 280) = action7;
  }
  {
    MemberCallbackRecord action8 = gShipCallbacks[21];
    action8.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 344) = action8;
  }
  {
    MemberCallbackRecord action9 = gShipCallbacks[7];
    action9.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 408) = action9;
  }
  {
    MemberCallbackRecord action10 = gShipCallbacks[8];
    action10.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 472) = action10;
  }
  {
    MemberCallbackRecord action11 = gShipCallbacks[5];
    action11.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5e88 + 536) = action11;
  }
  {
    MemberCallbackRecord action12 = gShipCallbacks[12];
    action12.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 24) = action12;
  }
  {
    MemberCallbackRecord action13 = gShipCallbacks[10];
    action13.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 88) = action13;
  }
  {
    MemberCallbackRecord action14 = gShipCallbacks[3];
    action14.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 152) = action14;
  }
  {
    MemberCallbackRecord action15 = gShipCallbacks[62];
    action15.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 216) = action15;
  }
  {
    MemberCallbackRecord action16 = gShipCallbacks[6];
    action16.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 280) = action16;
  }
  {
    MemberCallbackRecord action17 = gShipCallbacks[0];
    action17.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 344) = action17;
  }
  {
    MemberCallbackRecord action18 = gShipCallbacks[1];
    action18.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 408) = action18;
  }
  {
    MemberCallbackRecord action19 = gShipCallbacks[64];
    action19.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5c48 + 472) = action19;
  }
  {
    MemberCallbackRecord action20 = gShipCallbacks[29];
    action20.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5990 + 24) = action20;
  }
  {
    MemberCallbackRecord action21 = gShipCallbacks[63];
    action21.encodedThisAdjustment += -112;
    *(MemberCallbackRecord *)((u8 *)target_021e5990 + 88) = action21;
  }
}