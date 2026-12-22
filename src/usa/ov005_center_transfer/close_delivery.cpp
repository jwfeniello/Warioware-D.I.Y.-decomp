#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
typedef void (CenterScene::*Action)();
extern "C" SceneCallback gNoCallback;
extern "C" void StartCenterFadeIn(CenterScene *, SceneCallback), SetTopScreen(CenterScene *, int);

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
