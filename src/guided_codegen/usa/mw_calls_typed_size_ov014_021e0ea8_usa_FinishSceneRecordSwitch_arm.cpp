/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishSceneRecordSwitch ov014_021e0ea8_usa_FinishSceneRecordSwitch
#define gSaveManagerHigh target_021cad24
#define CopyRecordSlotDataFromSource target_021e2498
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define OpenRecordSlotPicker target_021e0ae8
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern volatile int target_021a2c28;
extern u8 target_021a2b6e, target_021a5d24[], target_021b5d24[],
    gSaveManagerHigh[], target_020ca010[];
extern MemberCallbackRecord target_021e2c00[], gNoCallback;
int IsValidArchiveHeader(u8 *);
void CopyRecordSlotDataFromSource(u8 *, u8 *, int, int), RestartControlAnimation(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int),
    target_021defd8(u8 *), OpenRecordSlotPicker(u8 *, int);
}

extern "C" void FinishSceneRecordSwitch(u8 *s) {
  CopyRecordSlotDataFromSource(s, target_021a5d24, s[0x5bc0], target_021a2c28);
  *(u8 *volatile *)(gSaveManagerHigh + 0xb2c) = target_021b5d24;
  target_021a2b6e = 0;
  *(int *)(s + 0x12968) = target_021a2c28;
  RestartControlAnimation(s + 56, 32);
  MemberCallbackRecord action = target_021e2c00[26];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 236) = action;
  ShowControlWithParams(s + 0x69c4, 2, 16, 1, 1);
  ResetMenuSoundState(target_020ca010, 16);
}
