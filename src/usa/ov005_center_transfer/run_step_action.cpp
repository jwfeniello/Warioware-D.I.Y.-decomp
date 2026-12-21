#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();

/* Runs requestStep if it is set. */
extern "C" void RunStepAction(CenterScene *scene) {
  CenterScene *receiver = scene;
  if (*(Callback *)&scene->requestStep)
    (receiver->*(*(Callback *)&scene->requestStep))();
}
