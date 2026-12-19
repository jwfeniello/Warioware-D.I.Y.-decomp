/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForCatalogSent ov005_021e82e8_usa_WaitForTransferResult
#define CheckSendStopped target_021fffb4
#define FinishDeliveryProgress target_021e6ec4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Step, receiver: the catalog is sent and the window was up for a second;
 * it closes. */
extern "C" void WaitForCatalogSent(CenterScene *scene) {
  scene->deliveryDone = scene->link->dataOut.send.base.progress;
  if (CheckSendStopped(scene))
    return;
  if (scene->link->dataOut.send.base.state == CENTER_LINK_DONE)
    FinishDeliveryProgress(scene);
  if (scene->link->dataOut.send.base.state == CENTER_LINK_DONE && scene->timer >= 60)
    scene->requestStep = gNoCallback;
}
