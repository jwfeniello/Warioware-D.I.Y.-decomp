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
