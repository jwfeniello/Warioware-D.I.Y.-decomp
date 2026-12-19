/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WatchLink ov005_021fff34_usa_ConfigureTransferPrompt
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
void StopWatchingLink(CenterScene *);
}

/* From now on an error of the wireless link is shown and then runs `onLost`.
 * With `needPartner` the partner leaving counts as one. */
extern "C" void WatchLink(CenterScene *scene, int watch, int needPartner, Callback onLost) {
  StopWatchingLink(scene);
  scene->watchesLink = watch;
  scene->watchesLinkInput = watch && needPartner;
  *(Callback *)&scene->onLinkLost = onLost;
}
