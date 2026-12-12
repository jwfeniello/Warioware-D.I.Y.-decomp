/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSceneRecordOnEntry ov014_021dee1c_usa_RestoreSceneRecordOnEntry
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define ShowControlWithParams target_02012198
#define OpenRecordSlotPicker target_021e0ae8
#define CopyRecordSlotDataFromSource target_021e2498
#define RestartControlAnimation target_0200f274
#define ResetMenuSoundState target_02005f8c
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

extern "C" void RestoreSceneRecordOnEntry(u8 *s) {
  if (target_021a2b6e) {
    u8 *record = target_021a5d24;
    if (IsValidArchiveHeader(record)) {
      if (!*(short *)(s + 0x2702)) {
        *(u8 *volatile *)(gSaveManagerHigh + 0xb2c) = record;
        target_021defd8(s);
        OpenRecordSlotPicker(s, 0);
      }
    } else {
      *(u8 *volatile *)(gSaveManagerHigh + 0xb2c) = target_021b5d24;
      target_021a2b6e = 0;
      *(int *)(s + 0x12968) = target_021a2c28;
      target_021defd8(s);
    }
  } else
    target_021defd8(s);
  ShowControlWithParams(s + 0x69c4, 1, 16, 1, 1);
  *(MemberCallbackRecord *)(s + 0x6a78) = gNoCallback;
}
