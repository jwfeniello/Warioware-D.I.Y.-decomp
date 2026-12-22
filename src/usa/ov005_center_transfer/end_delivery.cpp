#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"

/* Entries of the callback table, by number. */
#define gStep622CloseDelivery EndDelivery_data_02206310
typedef void (CenterScene::*Callback)();
extern "C" SceneCallback gStep622CloseDelivery, gNoCallback;
extern "C" void StartCenterFadeOut(CenterScene *, SceneCallback, int, int, int);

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
