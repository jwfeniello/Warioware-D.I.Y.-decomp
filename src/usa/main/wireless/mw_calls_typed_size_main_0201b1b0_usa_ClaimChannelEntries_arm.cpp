/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClaimChannelEntries main_0201b1b0_usa_ClaimChannelEntries
#define HasAvailableChannelEntries target_0201b138
#define ComputeChannelMask target_0201c684
#define EnqueueClaimRecord target_0201bcfc
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
/* AIDs a sender still has to serve (see HasAvailableChannelEntries) */
unsigned ComputeChannelMask(MpSRMgr *, unsigned destMask, unsigned doneMask);
int HasAvailableChannelEntries(MpSRMgr *, MpSendHandle *);
/* queues an MP_RECORD_CLAIM record for the remote port */
void EnqueueClaimRecord(MpSRMgr *, MpRemotePort *);
}

/* If every AID `sender` still has to serve has an unclaimed remote port
 * on its port, claims one per AID for the sender, queues a claim record
 * for each and returns 1; otherwise returns 0. */
extern "C" int ClaimChannelEntries(MpSRMgr *manager, MpSendHandle *sender) {
  if (!HasAvailableChannelEntries(manager, sender))
    return 0;
  unsigned mask = ComputeChannelMask(manager, sender->destMask, sender->base.doneMask);
  unsigned port = sender->port;
  unsigned claimed = 0;
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (!entry->owner && port == entry->port) {
      unsigned aid = entry->aid;
      if (!(mask & (1u << aid)))
        continue;
      if (!(claimed & (1u << aid))) {
        entry->owner = sender;
        claimed |= 1u << aid;
        EnqueueClaimRecord(manager, entry);
      }
    }
  }
  return 1;
}
