/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveMarkedChannelEntries main_0201af2c_usa_RemoveMarkedChannelEntries
#define RemoveChannelEntryAt target_0201b0d4
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void RemoveChannelEntryAt(MpSRMgr *, unsigned index);
}

/* Removes every remote port marked for removal; the sender that had
 * claimed one is told that its peer needs nothing more (doneMask). */
extern "C" void RemoveMarkedChannelEntries(MpSRMgr *manager) {
  int found;
  do {
    found = 0;
    for (unsigned i = 0; i < manager->remotePortCount; ++i) {
      MpRemotePort *port = &manager->remotePorts[i];
      if (port->removed) {
        if (port->owner)
          port->owner->base.doneMask |= 1u << port->aid;
        RemoveChannelEntryAt(manager, i);
        found = 1;
        break;
      }
    }
  } while (found);
}
