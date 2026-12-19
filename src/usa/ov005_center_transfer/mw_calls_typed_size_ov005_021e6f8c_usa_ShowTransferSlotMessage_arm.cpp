/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForNewCatalog ov005_021e6f8c_usa_ShowTransferSlotMessage
#define CheckReceiveStopped target_021fffd8
#define FinishDeliveryProgress target_021e6ec4
#define CancelPromptWindow target_020387d4
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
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
