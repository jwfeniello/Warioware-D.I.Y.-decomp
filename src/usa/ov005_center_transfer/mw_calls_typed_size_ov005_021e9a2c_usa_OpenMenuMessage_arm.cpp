/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShipToWii ov005_021e9a2c_usa_OpenMenuMessage
#define gCenterStepTellWiiProductComes target_02205c58
#define StartDelivery target_021fae40
#define WatchLink target_021fff34
#define StartLinkStep target_021fc26c
#define ShowCarriers target_021fc8ec
#define ShowWindowText target_021fcb2c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptPlain target_020386ec
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepTellWiiProductComes;
#define kStopWiiShipping gCenterSteps[408]  /* 021e966c */
#define kTellWiiProductComes gCenterStepTellWiiProductComes  /* 021e9b08 */
#define kGuardWiiShipShelf gCenterSteps[406]  /* 021e9638 */

/* Ships the product to the Wii: "Transmitting... Please wait.", and a
 * carrier crosses the top screen. */
extern "C" void ShipToWii(CenterScene *scene) {
  StartDelivery(scene, CENTER_ROUTE_WII_OUT, 0, 0);
  scene->deliveryTimed = 0;
  WatchLink(scene, 1, 1, kStopWiiShipping);
  StartLinkStep(scene, kTellWiiProductComes);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WII_OUT);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
  SceneCallback onClose = kGuardWiiShipShelf;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
}
