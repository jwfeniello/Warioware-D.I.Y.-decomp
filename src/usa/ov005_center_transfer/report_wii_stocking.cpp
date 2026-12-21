#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepSendWiiStockingResult;
#define kStopWiiExchangeAtShelf gCenterSteps[431]  /* 021e9320 */
#define kSendWiiStockingResult gCenterStepSendWiiStockingResult  /* 021e915c */
#define kLeaveWiiStockingShelf gCenterSteps[429]  /* 021e9310 */

/* The Wii's product has its place (or goes back): "Transmitting... Please
 * wait." while the Wii is told; the carrier walks back. */
extern "C" void ReportWiiStocking(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopWiiExchangeAtShelf);
  StartLinkStep(scene, kSendWiiStockingResult);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WII_IN_BACK);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x8e)), carrier, &scene->baseWindow1);
  SceneCallback onClose = kLeaveWiiStockingShelf;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
  StartDelivery(scene, CENTER_ROUTE_WII_IN, 1, scene->accepted != 0);
  scene->deliveryTimed = 0;
  if (scene->sendsCatalog)
    scene->deliveryTotal = CENTER_CATALOG_SIZE;
}
