/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPartner ov005_021fda48_usa_SelectAvailableTransferChannel
#define gMpMgr target_021a2b34
#define CopyChannelPeerRecord target_0201dffc
#define SelectControl target_02201b00
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep203UnselectPartners target_022055f8
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern unsigned char *gMpMgr;
extern Callback gStep203UnselectPartners;
int CopyChannelPeerRecord(unsigned char *session, int host); /* sets MpMgr.chosenParent */
void SelectControl(CenterScene *, MenuSprite *, Callback);
}

/* Press handler of the three rows of hosts: chooses the host, if it is still
 * there. */
extern "C" void SelectPartner(CenterScene *scene, MenuSprite *touched) {
  int found = 0;
  for (unsigned i = 0; i <= 2; i++) {
    if (touched == scene->friendChoices + i) {
      if (CopyChannelPeerRecord(gMpMgr, i)) {
        scene->partnerRow = i;
        found = 1;
      }
      break;
    }
  }
  if (found) {
    SelectControl(scene, touched, gStep203UnselectPartners);
    scene->isHost = 0;
  }
}
