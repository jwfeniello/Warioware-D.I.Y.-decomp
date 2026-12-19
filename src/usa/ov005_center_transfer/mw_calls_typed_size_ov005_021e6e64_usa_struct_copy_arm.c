/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForProductSent ov005_021e6e64_usa_struct_copy
#define CheckSendStopped target_021fffb4_a1
#define FinishDeliveryProgress target_021e6ec4_a1
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern int CheckSendStopped(CenterScene *scene);
extern void FinishDeliveryProgress(CenterScene *scene);
#define kReceiveNewCatalog gCenterSteps[503]  /* 021e6edc */

/* Step, sender: the carrier follows the bytes sent; arrives when all are
 * there. */
void WaitForProductSent(CenterScene *scene)
{
  int failed;
  int linked;
  scene->deliveryDone = scene->link->dataOut.send.base.progress;
  failed = CheckSendStopped(scene);
  linked = failed == 0;
  if (linked) {
    failed = scene->link->dataOut.send.base.state;
    if (failed == CENTER_LINK_DONE) {
      FinishDeliveryProgress(scene);
      scene->requestStep = kReceiveNewCatalog;
      return;
    }
  }
  return;
}
