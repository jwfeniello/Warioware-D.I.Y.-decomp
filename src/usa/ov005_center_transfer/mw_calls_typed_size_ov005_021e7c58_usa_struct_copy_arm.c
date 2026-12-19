/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckReceivedProduct ov005_021e7c58_usa_struct_copy
#define CheckReceiveStopped target_021fffd8_a1
#define FinishDeliveryProgress target_021e6ec4_a1
#define IsReceivedCreationValid target_022013c0_a2
#define StampReceivedCreation target_02202a14_a2
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern int CheckReceiveStopped(CenterScene *scene);
extern void FinishDeliveryProgress(CenterScene *scene);
#define kWaitForDelivery gCenterSteps[441]  /* 021e7cec */
extern int IsReceivedCreationValid(int scene, int kind);
extern void StampReceivedCreation(CenterScene *scene, int kind);

/* Step, receiver: the carrier follows the bytes received; once all are
 * there checks the product (a broken one ends the exchange) and marks it as
 * received. */
void CheckReceivedProduct(CenterScene *scene)
{
  int state;
  int linked;
  scene->deliveryDone = scene->link->dataIn.recv.base.progress;
  state = CheckReceiveStopped(scene);
  linked = state == 0;
  if (linked) {
    state = scene->link->dataIn.recv.base.state;
    if (state == CENTER_LINK_DONE) {
      state = IsReceivedCreationValid((int)scene, scene->productKind);
      if (state == 0) {
        scene->linkFailed = '\x01';
      }
      else {
        StampReceivedCreation(scene, scene->productKind);
      }
      FinishDeliveryProgress(scene);
      scene->requestStep = kWaitForDelivery;
      return;
    }
  }
  return;
}
