/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishLinkError ov005_021ffea4_usa_callback
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();
extern "C" void StopWatchingLink(CenterScene *);

/* The error of the link was confirmed: unlocks the controls, runs onLinkLost
 * and stops watching the link. */
extern "C" void FinishLinkError(CenterScene *scene) {
  scene->root.flags &= ~SCENE_CONTROL_LOCKED;
  CenterScene *receiver = scene;
  if (*(Callback *)&scene->onLinkLost)
    (receiver->*(*(Callback *)&scene->onLinkLost))();
  StopWatchingLink(scene);
}
