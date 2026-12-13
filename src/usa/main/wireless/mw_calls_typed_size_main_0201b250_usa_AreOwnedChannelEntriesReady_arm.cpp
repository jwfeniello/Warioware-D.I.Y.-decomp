/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreOwnedChannelEntriesReady main_0201b250_usa_AreOwnedChannelEntriesReady
/* NAMES END */
#include "wwdiy/multiplayer.h"

/* Whether the claim records of every remote port `sender` has claimed
 * have been sent (all marked ready). */
extern "C" int AreOwnedChannelEntriesReady(MpSRMgr *manager, MpSendHandle *sender) {
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (entry->owner == sender && !entry->ready)
      return 0;
  }
  return 1;
}
