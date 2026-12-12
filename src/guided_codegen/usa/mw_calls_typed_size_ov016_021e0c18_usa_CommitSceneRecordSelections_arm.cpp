/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSceneRecordSelections ov016_021e0c18_usa_CommitSceneRecordSelections
#define ActivateButtonAndPlaySound target_02037bd4
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define AnimateSceneDisplayWidget target_021e2a0c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define WriteEditedText_0203b3d0 target_0203b3d0
#define StartWidgetFadeInAnimation target_02042710
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[];
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetAnimationActive(u8 *, int),
    RestartControlAnimation(u8 *, int), StartWidgetFadeInAnimation(u8 *),
    ShowControlWithParams(u8 *, int, int, int, int);
}
extern "C" {
void AnimateSceneDisplayWidget(u8 *, u8 *, int), ComputeRecordChecksum(u8 *),
    ComputeSaveRecordChecksum(u8 *), WriteEditedText_0203b3d0(u8 *, u8 *);
}

extern "C" void CommitSceneRecordSelections(u8 *s,
                                                               u8 *widget) {
  s[88] |= 128;
  switch (*(int *)(s + 0xc6c0)) {
  case 1:
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6c8)) >= 0)
        (*(u8 **)(s + 0xc6bc))[168] = (*(int *)(s + 0xc6c8));
      if ((*(int *)(s + 0xc6cc)) >= 0)
        (*(u8 **)(s + 0xc6bc))[166] = (*(int *)(s + 0xc6cc));
    }
    *(int *)(s + 0xc6c4) = 2;
    SetAnimationActive(s + 0x56f0, 0);
    SetAnimationActive(s + 0xc84, 0);
    RestartControlAnimation(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[26];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 2:
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6d0)) >= 0)
        (*(u8 **)(s + 0xc6bc))[169] = (*(int *)(s + 0xc6d0));
      if ((*(int *)(s + 0xc6d4)) >= 0)
        (*(u8 **)(s + 0xc6bc))[167] = (*(int *)(s + 0xc6d4));
    }
    *(int *)(s + 0xc6c4) = 3;
    SetAnimationActive(s + 0xc84, 0);
    RestartControlAnimation(s + 56, 8);
    {
      MemberCallbackRecord action = target_021e53f0[44];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xec) = action;
    }
    break;
  case 3:
    ActivateButtonAndPlaySound(s, widget, 0, 1, 0);
    if ((*(u8 **)(s + 0xc6bc))) {
      if ((*(int *)(s + 0xc6d8)) >= 0)
        (*(u8 **)(s + 0xc6bc))[232] = (*(int *)(s + 0xc6d8));
    }
    *(int *)(s + 0xc6c4) = 4;
    AnimateSceneDisplayWidget(s, s + 0x5b40, 0);
    {
      MemberCallbackRecord action = target_021e53f0[46];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0x5bf4) = action;
    }
    *(int *)(s + 0xc39c) = 16;
    ShowControlWithParams(s + 0xc2d4, 2, 16, 8, 1);
    {
      MemberCallbackRecord action = target_021e53f0[13];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xc388) = action;
    }
    ComputeRecordChecksum((*(u8 **)(s + 0xc6bc)));
    ComputeSaveRecordChecksum((*(u8 **)(s + 0xc6bc)));
    break;
  case 4:
    if ((*(u8 **)(s + 0xc6bc))) {
      u8 *record = (*(u8 **)(s + 0xc6bc));
      record[163] = 0;
      WriteEditedText_0203b3d0(s + 0xc6f4, record + 91);
    }
    *(int *)(s + 0xc39c) = 48;
    ShowControlWithParams(s + 0xc2d4, 2, 16, 1, 1);
    {
      MemberCallbackRecord action = target_021e53f0[43];
      action.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)(s + 0xc388) = action;
    }
    break;
  }
}
