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
