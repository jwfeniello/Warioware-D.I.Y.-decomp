#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepReceiveProduct;
#define kOpenStockingShelf gCenterSteps[437]  /* 021e7d20 */
#define kReceiveProduct gCenterStepReceiveProduct  /* 021e7bc4 */
#define kStopExchange gCenterSteps[478]  /* 021e61b4 */

/* The partner sends a product (asked for or not): "Transmitting... Please
 * wait." while its kind and then the product come in; a carrier brings it
 * over the top screen. */
extern "C" void BeginReceiving(CenterScene *scene) {
  SetSignalShown(scene, 1, 0);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_DS_IN);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
  SceneCallback onClose = kOpenStockingShelf;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
  ReceiveFromPartner(scene, 0, &scene->productKind, 4);
  StartDelivery(scene, scene->isHost ? CENTER_ROUTE_DS_IN_HOST : CENTER_ROUTE_DS_IN_GUEST, 0, 0);
  scene->deliveryTimed = 0;
  StartLinkStep(scene, kReceiveProduct);
  WatchLink(scene, 1, 1, kStopExchange);
}
