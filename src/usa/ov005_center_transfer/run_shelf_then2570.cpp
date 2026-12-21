#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep637RunShelfThen2570 RunShelfThen2570_data_02206388
extern "C" void CloseDelivery(CenterScene *), HideFooterButtons(CenterScene *),
    StartCenterFadeIn(CenterScene *, SceneCallback);
extern "C" SceneCallback gNoCallback;
extern "C" SceneCallback gStep637RunShelfThen2570;
extern "C" int ReplaceStep(CenterScene *, SceneCallback);
typedef void (CenterScene::*Callback)();

/* After the fade of entry 216 or 612: waits as its own step until the product
 * is loaded, clears the screen, fades in and runs onPicked2. */
extern "C" void RunShelfThen2570(CenterScene *scene) {
  if (!ReplaceStep(scene, gStep637RunShelfThen2570) || !scene->saveIdle)
    return;
  CloseDelivery(scene);
  HideFooterButtons(scene);
  StartCenterFadeIn(scene, gNoCallback);
  CenterScene *receiver = scene;
  Callback &next = *(Callback *)&scene->onPicked2;
  (receiver->*next)();
}
