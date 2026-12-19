/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndDelivery ov005_021faf08_usa_callback_state
#define gNoCallback target_020bfc00
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
#define StopSoundEffect target_02005bb0
#define EndDelivery_data_02206310 target_02206310
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep622CloseDelivery EndDelivery_data_02206310
typedef void (CenterScene::*Callback)();
extern "C" SceneCallback gStep622CloseDelivery, gNoCallback;
extern "C" void StartCenterFadeOut(CenterScene *, SceneCallback, int, int, int),
    SetCenterStep(CenterScene *, int, SceneCallback), StopSoundEffect(void *, int);

/* Ends the delivery on the top screen: fades it out, and `handler` runs when
 * the picture is gone (at once if there was none). */
extern "C" void EndDelivery(CenterScene *scene, Callback handler) {
  StopSoundEffect(scene->soundB, 15);
  if (scene->deliveryShown) {
    *(Callback *)&scene->afterDelivery = handler;
    StartCenterFadeOut(scene, gStep622CloseDelivery, 0, 1, 0);
    SetCenterStep(scene, 0, gNoCallback);
  } else {
    (scene->*handler)();
  }
}
