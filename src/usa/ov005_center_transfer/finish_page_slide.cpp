#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();
extern "C" {
extern Callback gNoCallback;
}

/* The new page has slid in: unlocks the controls and runs onPageShown once. */
extern "C" void FinishPageSlide(CenterScene *scene) {
  scene->root.flags &= ~SCENE_CONTROL_LOCKED;
  if (*(Callback *)&scene->onPageShown) {
    (scene->*(*(Callback *)&scene->onPageShown))();
    *(Callback *)&scene->onPageShown = gNoCallback;
  }
}
