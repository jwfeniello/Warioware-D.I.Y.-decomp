#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep277RunShelfThen2578 RunShelfThen2578_data_02205848
extern "C" void CloseDelivery(CenterScene *), HideFooterButtons(CenterScene *),
    StartCenterFadeIn(CenterScene *, SceneCallback);
extern "C" SceneCallback gNoCallback;
extern "C" SceneCallback gStep277RunShelfThen2578;
extern "C" int ReplaceStep(CenterScene *, SceneCallback);
typedef void (CenterScene::*Callback)();

/* The same as RunShelfThen2570 for onPicked3. */
extern "C" void RunShelfThen2578(CenterScene *scene) {
  if (!ReplaceStep(scene, gStep277RunShelfThen2578) || !scene->saveIdle)
    return;
  CloseDelivery(scene);
  HideFooterButtons(scene);
  StartCenterFadeIn(scene, gNoCallback);
  CenterScene *receiver = scene;
  Callback &next = *(Callback *)&scene->onPicked3;
  (receiver->*next)();
}
