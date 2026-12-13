/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveQueuedRecord main_0201bfc8_usa_lines
#define SetRecordAndSize target_0201b79c_a2
#define FindChannelSlotById target_0201bf60_a2
#define ClearChannelRecord target_0201b554_a2
#define CopyChannelRecord target_020196a0_a2
#define ReleaseChannelSlotByPointer target_02019b7c_a2
#define EnqueueChannelRecord target_0201b9c4_a2
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
#define true 1
#define false 0
extern s32 SetRecordAndSize(u32 *, s32);
/* the record sender currently sending `record`, if any */
extern s32 FindChannelSlotById(s32, s32);
extern u32 ClearChannelRecord(u32, u32);
extern void * CopyChannelRecord(void *, MpRecord *);
extern void ReleaseChannelSlotByPointer(void *, void *);
extern void EnqueueChannelRecord(s32, u8 *);

/* Removes `record` from the send queue: a record sender still sending it
 * is unlisted and loses its record, the later queue entries move down and
 * the storage slot is freed. A record with a resend interval is queued
 * again as a fresh copy. */
void RemoveQueuedRecord(MpSRMgr *manager,MpRecord *record)

{
  bool shifting;
  uint *sender;
  uint i;
  bool repeats;
  u8 copy [MP_RECORD_SIZE];
  
  shifting = false;
  repeats = record->interval != 0;
  if (manager->queueCount != 0) {
    if (repeats) {
      CopyChannelRecord(copy,record);
    }
    sender = (uint *)FindChannelSlotById((int)manager,(int)record);
    if (sender != (uint *)0x0) {
      ReleaseChannelSlotByPointer(manager,sender);
      SetRecordAndSize(sender,0);
    }
    for (i = 0; i < manager->queueCount - 1U; i = i + 1) {
      if ((shifting) || (manager->queue[i] == record)) {
        shifting = true;
        manager->queue[i] = manager->queue[i + 1];
      }
    }
    manager->queueCount = manager->queueCount - 1U;
    ClearChannelRecord((uint)manager,(uint)record);
    if (repeats) {
      EnqueueChannelRecord((int)manager,copy);
    }
  }
  return;
}
