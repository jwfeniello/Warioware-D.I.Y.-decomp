/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunShelfThen2570 ov005_021fa428_usa_member_update
#define CloseDelivery target_021fb6cc
#define HideFooterButtons target_0220193c
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define ReplaceStep target_021fc664
#define RunShelfThen2570_data_02206388 target_02206388
/* NAMES END */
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
