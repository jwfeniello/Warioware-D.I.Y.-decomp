/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveOwnedChannelEntries main_0201b298_usa_RemoveOwnedChannelEntries
#define QueueMpRejectRecord target_0201bd40
#define RemoveChannelEntryAt target_0201b0d4
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* queues an MP_RECORD_REJECT record for `tag` to `aid` */
void QueueMpRejectRecord(MpSRMgr *, unsigned aid, unsigned tag);
void RemoveChannelEntryAt(MpSRMgr *, unsigned index);
}

/* Removes every remote port `sender` has claimed, queuing a reject record
 * to its peer for each when `notify` is set. The managers' record senders
 * (ports 13 and 14) claim none and are skipped. */
extern "C" void RemoveOwnedChannelEntries(MpSRMgr *manager, MpSendHandle *sender, int notify) {
  if (sender->port == MP_PORT_RECORDS)
    return;
  if (sender->port == MP_PORT_RECORDS_8_TO_10)
    return;
  int found;
  do {
    found = 0;
    for (unsigned i = 0; i < manager->remotePortCount; ++i) {
      MpRemotePort *entry = &manager->remotePorts[i];
      if (entry->owner == sender) {
        if (notify)
          QueueMpRejectRecord(manager, entry->aid, entry->tag);
        RemoveChannelEntryAt(manager, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
