#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForWiiStocking gCenterSteps[162]  /* 021e9d5c */

/* Step, shipping: the carrier follows the bytes sent. When all are there
 * the window closes and the Wii's player has to put the product away. */
extern "C" void WaitForWiiProductSent(CenterScene *scene) {
  scene->deliveryDone = scene->link->dataOut.send.base.progress;
  int done = AreHandlesDoneB(scene, 1, 0, 0);
  if (done == 0)
    return;
  FinishDeliveryProgress(scene);
  {
    SceneCallback onClose = kWaitForWiiStocking;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
  }
  scene->requestStep = gNoCallback;
}
