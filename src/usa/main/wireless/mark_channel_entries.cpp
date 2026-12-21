#include "wwdiy/multiplayer.h"

/* Marks every remote port of peer `aid` for removal (SetChannelActive
 * does this when the peer disconnects). */
extern "C" void MarkChannelEntries(MpSRMgr *manager, unsigned aid) {
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (entry->aid == aid) {
      entry->removed = 1;
    }
  }
}
