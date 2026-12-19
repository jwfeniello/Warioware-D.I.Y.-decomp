/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunShelfThen2578 ov005_021fa4a4_usa_member_update
#define CloseDelivery target_021fb6cc
#define HideFooterButtons target_0220193c
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define ReplaceStep target_021fc664
#define RunShelfThen2578_data_02205848 target_02205848
/* NAMES END */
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
