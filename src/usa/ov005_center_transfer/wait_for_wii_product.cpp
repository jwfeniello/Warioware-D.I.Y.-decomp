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
