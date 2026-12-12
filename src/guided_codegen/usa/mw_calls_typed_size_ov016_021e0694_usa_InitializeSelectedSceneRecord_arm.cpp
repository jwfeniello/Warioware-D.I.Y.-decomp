/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeSelectedSceneRecord ov016_021e0694_usa_InitializeSelectedSceneRecord
#define gSaveManager target_021a2d24
#define gEditLock target_021a2c24
#define SetControlVisibility target_0200ea20
#define IncrementLifetimeCounterAndResetWork target_0202b318
#define IncrementCounter06c8AndResetWork target_0202b380
#define IncrementSaveCountersAndUpdate target_0202b3e8
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define SetSceneRecordIconByMode target_021e07a8
#define UpdateSceneRecordProgress target_021e0810
#define InitSelectedSceneRecordWidget target_021e0984
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021e53f0[];
extern int gEditLock, target_021a2c90;
extern u8 gSaveManager[];
void SetControlVisibility(u8 *, int), IncrementLifetimeCounterAndResetWork(u8 *, int),
    IncrementCounter06c8AndResetWork(u8 *, int), IncrementSaveCountersAndUpdate(u8 *), ComputeRecordChecksum(u8 *),
    ComputeSaveRecordChecksum(u8 *), SetSceneRecordIconByMode(u8 *), UpdateSceneRecordProgress(u8 *),
    InitSelectedSceneRecordWidget(u8 *);
}

extern "C" void InitializeSelectedSceneRecord(u8 *s) {
  s[88] |= 128;
  MemberCallbackRecord action = target_021e53f0[58];
  action.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0xc1f8) = action;
  SetControlVisibility(s + 0x9120, 1);
  switch (gEditLock) {
  case 0:
    IncrementLifetimeCounterAndResetWork(gSaveManager, target_021a2c90);
    break;
  case 3:
    IncrementCounter06c8AndResetWork(gSaveManager, target_021a2c90);
    break;
  case 2:
    IncrementSaveCountersAndUpdate(gSaveManager);
    break;
  }
  ComputeRecordChecksum(*(u8 **)(s + 0xc6bc));
  ComputeSaveRecordChecksum(*(u8 **)(s + 0xc6bc));
  switch (gEditLock) {
  case 0:
    SetSceneRecordIconByMode(s);
    break;
  case 3:
    UpdateSceneRecordProgress(s);
    break;
  case 2:
    InitSelectedSceneRecordWidget(s);
    break;
  }
}
