/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AddChannelEntry main_0201afa8_usa_AddChannelEntry
#define QueueRejectRecord target_0201bd40
#define ClearChannelEntryStruct target_0201aed4
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* queues an MP_RECORD_REJECT record for `tag` to `aid` */
void QueueRejectRecord(MpSRMgr *, unsigned aid, unsigned tag);
void ClearChannelEntryStruct(MpSRMgr *, MpRemotePort *);
}

/* Records a receiver that peer `aid` has opened on `port` with `tag` (an
 * MP_RECORD_OPEN record), unless it is already listed. When the list is
 * full the open is answered with a reject record instead. */
extern "C" void AddChannelEntry(MpSRMgr *manager, unsigned aid, unsigned port, unsigned tag) {
  if (manager->remotePortCount >= MP_MAX_REMOTE_PORTS) {
    QueueRejectRecord(manager, aid, tag);
    return;
  }
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (entry->aid == aid && entry->tag == tag && entry->port == port)
      return;
  }
  MpRemotePort *entry = &manager->remotePorts[manager->remotePortCount];
  ClearChannelEntryStruct(manager, entry);
  entry->tag = tag;
  entry->aid = aid;
  entry->port = port;
  entry->ready = 0;
  ++manager->remotePortCount;
}
