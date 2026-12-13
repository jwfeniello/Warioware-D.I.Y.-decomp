/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelEntry main_0201b050_usa_MarkChannelEntry
/* NAMES END */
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
