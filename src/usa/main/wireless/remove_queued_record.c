#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
#define true 1
#define false 0
extern s32 SetMpRecordToSend(u32 *, s32);
/* the record sender currently sending `record`, if any */
extern s32 FindMpSenderOfRecord(s32, s32);
extern u32 ClearMpRecord(u32, u32);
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
    sender = (uint *)FindMpSenderOfRecord((int)manager,(int)record);
    if (sender != (uint *)0x0) {
      ReleaseChannelSlotByPointer(manager,sender);
      SetMpRecordToSend(sender,0);
    }
    for (i = 0; i < manager->queueCount - 1U; i = i + 1) {
      if ((shifting) || (manager->queue[i] == record)) {
        shifting = true;
        manager->queue[i] = manager->queue[i + 1];
      }
    }
    manager->queueCount = manager->queueCount - 1U;
    ClearMpRecord((uint)manager,(uint)record);
    if (repeats) {
      EnqueueChannelRecord((int)manager,copy);
    }
  }
  return;
}
