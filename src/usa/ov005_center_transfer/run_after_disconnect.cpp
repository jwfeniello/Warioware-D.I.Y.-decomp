#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();
extern "C" {
extern Callback gNoCallback;
}

/* Runs afterDisconnect once. */
extern "C" void RunAfterDisconnect(CenterScene *scene) {
  if (*(Callback *)&scene->afterDisconnect) {
    (scene->*(*(Callback *)&scene->afterDisconnect))();
  }
  *(Callback *)&scene->afterDisconnect = gNoCallback;
}
