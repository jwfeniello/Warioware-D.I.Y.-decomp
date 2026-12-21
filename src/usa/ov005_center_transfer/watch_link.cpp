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
