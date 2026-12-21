#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepReceiveWiiProduct;
#define kStopWiiExchange gCenterSteps2[117]  /* 021e8f1c */
#define kReceiveWiiProduct gCenterStepReceiveWiiProduct  /* 021e8d68 */
#define kOpenWiiStockingShelf gCenterSteps2[126]  /* 021e8e90 */

/* The Wii sends a product: "Transmitting... Please wait." */
extern "C" void BeginWiiDelivery(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopWiiExchange);
  StartLinkStep(scene, kReceiveWiiProduct);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WII_IN);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
  SceneCallback onClose = kOpenWiiStockingShelf;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
  StartDelivery(scene, CENTER_ROUTE_WII_IN, 0, 0);
  scene->deliveryTimed = 0;
}
