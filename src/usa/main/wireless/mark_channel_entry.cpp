#include "wwdiy/multiplayer.h"

/* Marks the remote port of peer `aid` with `tag` for removal (probably on
 * an MP_RECORD_CLOSE record). */
extern "C" void MarkChannelEntry(MpSRMgr *manager, unsigned aid, unsigned tag) {
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *entry = &manager->remotePorts[i];
    if (entry->aid == aid && entry->tag == tag) {
      entry->removed = 1;
      return;
    }
  }
}
