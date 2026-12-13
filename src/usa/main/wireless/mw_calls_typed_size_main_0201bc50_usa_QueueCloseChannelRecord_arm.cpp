/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueCloseChannelRecord main_0201bc50_usa_QueueCloseChannelRecord
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define FindChannelSlotById target_0201bf60
#define RemoveQueuedRecord target_0201bfc8
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void ClearChannelRecord(MpSRMgr *, MpRecord *),
    EnqueueChannelRecord(MpSRMgr *, MpRecord *);
/* the record sender currently sending `record`, if any */
int FindChannelSlotById(MpSRMgr *, MpRecord *);
/* removes a record from the queue */
void RemoveQueuedRecord(MpSRMgr *, MpRecord *);
}

/* Announces that `receiver` closes: if its OPEN record is still queued
 * and not being sent, that record is just removed; otherwise a CLOSE
 * record with the receiver's tag is queued to its peer. */
extern "C" void QueueCloseChannelRecord(MpSRMgr *manager, MpRecvHandle *receiver) {
  MpRecord record;
  ClearChannelRecord(manager, &record);
  record.kind = MP_RECORD_CLOSE;
  record.aid = receiver->aid;
  MP_RECORD_TAG(&record) = receiver->tag;
  for (unsigned i = 0; i < manager->queueCount; ++i) {
    MpRecord *queued = manager->queue[i];
    if (queued->kind == MP_RECORD_OPEN && queued->aid == record.aid &&
        MP_RECORD_TAG(queued) == MP_RECORD_TAG(&record) &&
        !FindChannelSlotById(manager, queued)) {
      RemoveQueuedRecord(manager, queued);
      return;
    }
  }
  EnqueueChannelRecord(manager, &record);
}
