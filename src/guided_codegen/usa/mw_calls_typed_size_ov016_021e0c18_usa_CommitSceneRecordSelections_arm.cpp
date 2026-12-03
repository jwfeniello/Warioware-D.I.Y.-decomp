#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[];
void target_02037bd4(u8 *, u8 *, int, int, int), target_0200ee2c(u8 *, int),
    target_0200f274(u8 *, int), target_02042710(u8 *),
    target_02012198(u8 *, int, int, int, int);
}
extern "C" {
void target_021e2a0c(u8 *, u8 *, int), target_0202d8dc(u8 *),
    target_0202d914(u8 *), target_0203b3d0(u8 *, u8 *);
}

extern "C" void ov016_021e0c18_usa_CommitSceneRecordSelections(u8 *s,
                                                               u8 *widget) {
  s[88] |= 128;
  switch (*(int *)(s + 0xc6c0)) {
  case 1:
    target_02037bd4(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6c8)) >= 0)
        (*(u8 **)(s + 0xc6bc))[168] = (*(int *)(s + 0xc6c8));
      if ((*(int *)(s + 0xc6cc)) >= 0)
        (*(u8 **)(s + 0xc6bc))[166] = (*(int *)(s + 0xc6cc));
    }
    *(int *)(s + 0xc6c4) = 2;
    target_0200ee2c(s + 0x56f0, 0);
    target_0200ee2c(s + 0xc84, 0);
    target_0200f274(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[26];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 2:
    target_02037bd4(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6d0)) >= 0)
        (*(u8 **)(s + 0xc6bc))[169] = (*(int *)(s + 0xc6d0));
      if ((*(int *)(s + 0xc6d4)) >= 0)
        (*(u8 **)(s + 0xc6bc))[167] = (*(int *)(s + 0xc6d4));
    }
    *(int *)(s + 0xc6c4) = 3;
    target_0200ee2c(s + 0xc84, 0);
    target_0200f274(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[44];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 3:
    target_02037bd4(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6d8)) >= 0)
        (*(u8 **)(s + 0xc6bc))[232] = (*(int *)(s + 0xc6d8));
    }
    *(int *)(s + 0xc6c4) = 4;
    target_021e2a0c(s, s + 0x5b40, 0);
    {
      MemberCallbackRecord action = target_021e53f0[46];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x5bf4) = action;
    }
    *(int *)(s + 0xc39c) = 16;
    target_02012198(s + 0xc2d4, 2, 16, 8, 1);
    {
      MemberCallbackRecord action = target_021e53f0[13];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xc388) = action;
    }
    target_0202d8dc((*(u8 **)(s + 0xc6bc)));
    target_0202d914((*(u8 **)(s + 0xc6bc)));
    break;
  case 4:
    if ((*(u8 **)(s + 0xc6bc))) {
      u8 *record = (*(u8 **)(s + 0xc6bc));
      record[163] = 0;
      target_0203b3d0(s + 0xc6f4, record + 91);
    }
    *(int *)(s + 0xc39c) = 48;
    target_02012198(s + 0xc2d4, 2, 16, 1, 1);
    {
      MemberCallbackRecord action = target_021e53f0[43];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xc388) = action;
    }
    break;
  }
}
