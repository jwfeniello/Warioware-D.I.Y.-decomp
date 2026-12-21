#include "wwdiy/multiplayer.h"
extern "C" {
/* AIDs a sender still has to serve: its destMask without doneMask (on the
 * parent also without AID 0; a child only serves the parent) */
unsigned GetMpDestMask(MpSRMgr *, unsigned destMask, unsigned doneMask);
}

/* Whether every AID `sender` still has to serve has an unclaimed remote
 * port on the sender's port. */
extern "C" int
HasAvailableChannelEntries(MpSRMgr *manager, MpSendHandle *sender) {
  unsigned mask = GetMpDestMask(manager, sender->destMask, sender->base.doneMask);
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
