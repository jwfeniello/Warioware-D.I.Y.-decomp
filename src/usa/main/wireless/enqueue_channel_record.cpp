#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_wireless.h"
extern "C" {
void CopyChannelRecord(MpRecord *destination, MpRecord *source);
}

/* Queues a copy of `record` for sending, if its AID is a connected peer:
 * the copy goes into the first free storage slot and the end of the
 * queue. A full queue only sets queueOverflow. */
extern "C" void EnqueueChannelRecord(MpSRMgr *manager, MpRecord *record) {
  if (record->aid >= MP_MAX_PEERS)
    return;
  if (!manager->peers[record->aid].connected)
    return;
  if (manager->queueCount >= MP_MAX_RECORDS) {
    manager->queueOverflow = 1;
    return;
  }
  for (unsigned i = 0; i < MP_MAX_RECORDS; ++i) {
    if (!manager->records[i].kind) {
      MpRecord *slot = &manager->records[i];
      CopyChannelRecord(slot, record);
      manager->queue[manager->queueCount] = slot;
      ++manager->queueCount;
      return;
    }
  }
  MpAssertFailed(3142);
}
