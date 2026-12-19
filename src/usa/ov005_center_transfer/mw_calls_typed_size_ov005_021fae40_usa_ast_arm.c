/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartDelivery ov005_021fae40_usa_ast
#define ShowCase target_02201e48
#define StartCenterFadeOut target_0220276c
#define gNoCallback target_020bfc00
#define StartDelivery_data_02206328 target_02206328
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep625SetUpDeliveryStep StartDelivery_data_02206328
void ShowCase();
void StartCenterFadeOut();
extern SceneCallback gNoCallback;
extern SceneCallback gStep625SetUpDeliveryStep;
void target_021fb0bc();                /* SetUpDelivery */

/* Starts a delivery on the top screen: after a fade a carrier walks over the
 * street with the product (gCenterDeliveries[route]), as far as deliveryDone
 * of deliveryTotal bytes have moved (the steps of the exchange set them;
 * 0 of 1 here). `returns` has it come in instead of leave, `loaded` with the
 * product in its hands. While a delivery is shown the next one starts without
 * a fade. */
void StartDelivery(CenterScene *scene, int route, signed char returns, signed char loaded)
{
  CenterScene *target;
  target = scene;
  target->deliveryRoute = route;
  if (target->deliveryShown == 0)
  {
    target->streetScroll = 0;
  }
  target->carrierX = -0x1E;
  target->carrierAcceleration = 0;
  target->deliveryTotal = 1;
  target->deliveryDone = 0;
  target->deliveryTimed = 1;
  target->deliveryReturns = returns;
  target->deliveryLoaded = loaded;
  target->deliveryArrived = 0;
  target->afterDelivery = gNoCallback;
  if (target->deliveryShown == 0)
  {
    StartCenterFadeOut(scene, gStep625SetUpDeliveryStep, 0, 1, 0);
    ShowCase(scene, 0, 0, 0);
  }
  else
  {
    target_021fb0bc(scene);
  }
  target->deliveryShown = 1U;
}
