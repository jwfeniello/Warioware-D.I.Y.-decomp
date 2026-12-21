#include "wwdiy/center_exchange.h"
extern "C" void CloseDelivery(CenterScene *), HideFooterButtons(CenterScene *),
    StartCenterFadeIn(CenterScene *, SceneCallback);
extern "C" SceneCallback gNoCallback;
extern "C" int CanRunStep(CenterScene *);
typedef void (CenterScene::*Callback)();

/* Leaves the shelf page behind the dark screen: BG2 back in place, the
 * buttons hidden, a delivery picture removed, then fades in and runs the
 * page's onShelfBack. Waits while a product is still being loaded. */
extern "C" void LeaveShelf(CenterScene *scene) {
  if (!CanRunStep(scene) || !scene->saveIdle)
    return;
  gScreens[SCREEN_MAIN].bgScroll[2][1] = 0;
  gScreens[SCREEN_MAIN].bgScroll[2][0] = 0;
  HideFooterButtons(scene);
  CloseDelivery(scene);
  StartCenterFadeIn(scene, gNoCallback);
  CenterScene *receiver = scene;
  Callback &back = *(Callback *)&scene->onShelfBack;
  (receiver->*back)();
}
