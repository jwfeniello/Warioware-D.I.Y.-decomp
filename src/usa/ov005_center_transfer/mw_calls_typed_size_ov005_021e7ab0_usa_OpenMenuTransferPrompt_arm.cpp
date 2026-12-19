/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginReceiving ov005_021e7ab0_usa_OpenMenuTransferPrompt
#define gCenterStepReceiveProduct target_02205e98
#define SetSignalShown target_02201bec
#define ShowCarriers target_021fc8ec
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptPlain target_020386ec
#define ReceiveFromPartner target_021ff694
#define StartDelivery target_021fae40
#define StartLinkStep target_021fc26c
#define WatchLink target_021fff34
/* NAMES END */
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
