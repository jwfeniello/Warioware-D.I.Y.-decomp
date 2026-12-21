#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kDoNothing_021e552c gCenterSteps[501]  /* 021e552c */
#define kShowSendResult gCenterSteps[500]  /* 021e7050 */

/* Step, sender: the new catalog has come; closes "Transmitting..." and goes
 * on with ShowSendResult. */
extern "C" void WaitForNewCatalog(CenterScene *scene) {
  scene->deliveryDone = scene->link->dataIn.recv.base.progress;
  if (!CheckReceiveStopped(scene) && scene->link->dataIn.recv.base.state == CENTER_LINK_DONE) {
    FinishDeliveryProgress(scene);
    scene->requestStep = kDoNothing_021e552c;
    SceneCallback onClose = kShowSendResult;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    CancelPromptWindow(scene);
    ShowHint(
        scene, GetMessageString(gMessageBank, scene->sending ? CENTER_MESSAGE(0x0d) : CENTER_MESSAGE(0x0e)), 0);
  }
}
