#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void StopWatchingLink(CenterScene *), CloseLinkNow(CenterScene *),
    RunAfterDisconnect(CenterScene *);
}

/* Stops watching the link, closes it and runs `next`. */
extern "C" void CloseLinkThen(CenterScene *scene, Callback next) {
  *(Callback *)&scene->afterDisconnect = next;
  StopWatchingLink(scene);
  SetCenterStep(scene, 0, gNoCallback);
  CloseLinkNow(scene);
  RunAfterDisconnect(scene);
}
