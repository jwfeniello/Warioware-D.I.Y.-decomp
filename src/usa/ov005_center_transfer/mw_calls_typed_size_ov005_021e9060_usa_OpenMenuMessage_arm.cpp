/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReportWiiStocking ov005_021e9060_usa_OpenMenuMessage
#define gCenterStepSendWiiStockingResult target_02205d10
#define WatchLink target_021fff34
#define StartLinkStep target_021fc26c
#define ShowCarriers target_021fc8ec
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptPlain target_020386ec
#define StartDelivery target_021fae40
/* NAMES END */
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
