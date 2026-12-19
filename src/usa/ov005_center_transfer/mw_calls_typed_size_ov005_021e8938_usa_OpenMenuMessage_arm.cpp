/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiProduct ov005_021e8938_usa_OpenMenuMessage
#define gCenterStepTellWiiReady target_022060a8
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
extern "C" SceneCallback gCenterStepTellWiiReady;
#define kStopWiiExchange gCenterSteps2[32]  /* 021e8f1c */
#define kTellWiiReady gCenterStepTellWiiReady  /* 021e89f4 */
#define kBeginWiiDelivery gCenterSteps2[48]  /* 021e8c58 */

/* The card "Receive" of the Wii menu: "Awaiting input from Wii." until the
 * player there has chosen a product. */
extern "C" void WaitForWiiProduct(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopWiiExchange);
  StartLinkStep(scene, kTellWiiReady);
  MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WAITING);
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x97)), carrier, &scene->baseWindow1);
  SceneCallback onClose = kBeginWiiDelivery;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, carrier, onClose);
}
