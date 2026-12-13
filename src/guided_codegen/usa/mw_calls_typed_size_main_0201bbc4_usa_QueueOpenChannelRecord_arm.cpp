/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueOpenChannelRecord main_0201bbc4_usa_QueueOpenChannelRecord
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define SetRecordBlockField30 target_02018c00
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void ClearChannelRecord(MpSRMgr *, MpRecord *),
    EnqueueChannelRecord(MpSRMgr *, MpRecord *),
    /* sets MpRecvHandle.tag */
    SetRecordBlockField30(MpRecvHandle *, unsigned tag);
}

/* Gives `receiver` the next tag (never 0) and queues an OPEN record with
 * the tag and the receiver's port to the receiver's peer. */
extern "C" void QueueOpenChannelRecord(MpSRMgr *manager, MpRecvHandle *receiver) {
  MpRecord record;
  ClearChannelRecord(manager, &record);
  record.kind = MP_RECORD_OPEN;
  record.aid = receiver->aid;
  if (!manager->nextTag)
    manager->nextTag = 1;
  MP_RECORD_TAG(&record) = manager->nextTag;
  record.u.bytes[4] = receiver->port;   /* the byte at 0x08 */
  SetRecordBlockField30(receiver, manager->nextTag);
  if (manager->nextTag == ~0u)
    manager->nextTag = 1;
  else
    ++manager->nextTag;
  EnqueueChannelRecord(manager, &record);
}
