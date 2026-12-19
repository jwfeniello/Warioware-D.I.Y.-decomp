/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunStepAction ov005_021fc198_usa_callback
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();

/* Runs requestStep if it is set. */
extern "C" void RunStepAction(CenterScene *scene) {
  CenterScene *receiver = scene;
  if (*(Callback *)&scene->requestStep)
    (receiver->*(*(Callback *)&scene->requestStep))();
}
