/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseLinkThen ov005_021ffb5c_usa_InitializeTransferPrompt
#define gNoCallback target_020bfc00
#define StopWatchingLink target_021fff00
#define CloseLinkNow target_021ffbb4
#define RunAfterDisconnect target_021ffc0c
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void StopWatchingLink(CenterScene *), CloseLinkNow(CenterScene *),
    RunAfterDisconnect(CenterScene *), SetCenterStep(CenterScene *, int, Callback);
}

/* Stops watching the link, closes it and runs `next`. */
extern "C" void CloseLinkThen(CenterScene *scene, Callback next) {
  *(Callback *)&scene->afterDisconnect = next;
  StopWatchingLink(scene);
  SetCenterStep(scene, 0, gNoCallback);
  CloseLinkNow(scene);
  RunAfterDisconnect(scene);
}
