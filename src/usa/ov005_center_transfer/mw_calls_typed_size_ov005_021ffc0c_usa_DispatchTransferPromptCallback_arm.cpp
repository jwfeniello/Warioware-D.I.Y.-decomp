/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunAfterDisconnect ov005_021ffc0c_usa_DispatchTransferPromptCallback
#define gNoCallback target_020bfc00
/* NAMES END */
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
