/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendStockingResult ov005_021e8130_usa_SelectMenuStatusMessage
#define gCenterStepSendNewCatalog target_02205e38
#define StartLinkStep target_021fc26c
#define WatchLink target_021fff34
#define SendToPartner target_021ff5e0
#define ShowCarriers target_021fc8ec
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptPlain target_020386ec
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepSendNewCatalog;
#define kSendNewCatalog gCenterStepSendNewCatalog  /* 021e8218 */
#define kStopExchangeAfterStocking gCenterSteps[466]  /* 021e8480 */
#define kShowStockingResult gCenterSteps[465]  /* 021e8368 */

/* The shelf is saved: tells the sender whether the product was kept.
 * "Sending new catalog... Please wait." when his copy of the catalog is out
 * of date, else "Transmitting..."; the carrier walks back. */
extern "C" void SendStockingResult(CenterScene *scene) {
  StartLinkStep(scene, kSendNewCatalog);
  WatchLink(scene, 1, 1, kStopExchangeAfterStocking);
  SendToPartner(scene, 0, &scene->accepted, 4);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_DS_IN_BACK);
  ShowWindowText(
      scene, GetMessageString(gMessageBank, scene->sendsCatalog ? CENTER_MESSAGE(0x8d) : CENTER_MESSAGE(0x8e)),
      carrier, &scene->baseWindow1);
  SceneCallback onClose = kShowStockingResult;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
}
