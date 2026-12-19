/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseDelivery ov005_021fb6cc_usa_state_callback
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartCenterFadeIn target_02202800
#define SetTopScreen target_021fa5b0
#define StopSoundEffect target_02005bb0
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Action)();
extern "C" SceneCallback gNoCallback;
extern "C" void SetControlVisibility(void *, int), StartCenterFadeIn(CenterScene *, SceneCallback),
    SetTopScreen(CenterScene *, int), StopSoundEffect(void *, int);

/* Takes the delivery off the top screen behind the dark screen and puts the
 * Center's sprites and the hall back; then fades in and runs afterDelivery if
 * it is set. Does nothing when no delivery is shown. */
extern "C" void CloseDelivery(CenterScene *scene) {
  if (!scene->deliveryShown)
    return;
  scene->deliveryShown = 0;
  scene->deliveryFailed = 0;
  scene->control28480.step = gNoCallback;
  for (int i = 0; i < 7; i++)
    SetControlVisibility(&scene->topSprites[i], scene->topSpriteShown[i]);
  SetControlVisibility(&scene->topSprites[CENTER_TOP_CARRIER], 0);
  SetControlVisibility(&scene->topSprites[CENTER_TOP_BOXES], 0);
  if (*(Action *)&scene->afterDelivery) {
    StartCenterFadeIn(scene, gNoCallback);
    (scene->*(*(Action *)&scene->afterDelivery))();
    scene->afterDelivery = gNoCallback;
  }
  SetTopScreen(scene, CENTER_TOP_LAYOUT_HALL);
  StopSoundEffect(scene->soundB, 15);
}
