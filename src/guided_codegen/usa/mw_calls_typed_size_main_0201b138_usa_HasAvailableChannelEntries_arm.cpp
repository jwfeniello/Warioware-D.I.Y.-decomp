/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasAvailableChannelEntries main_0201b138_usa_HasAvailableChannelEntries
#define ComputeChannelMask target_0201c684
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* AIDs a sender still has to serve: its destMask without doneMask (on the
 * parent also without AID 0; a child only serves the parent) */
unsigned ComputeChannelMask(MpSRMgr *, unsigned destMask, unsigned doneMask);
}

/* Whether every AID `sender` still has to serve has an unclaimed remote
 * port on the sender's port. */
extern "C" int
HasAvailableChannelEntries(MpSRMgr *manager, MpSendHandle *sender) {
  unsigned mask = ComputeChannelMask(manager, sender->destMask, sender->base.doneMask);
  unsigned port = sender->port;
  unsigned found = 0;
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (!entry->owner && port == entry->port && (mask & (1u << entry->aid))) {
      found |= 1u << entry->aid;
    }
  }
  return found == mask;
}
