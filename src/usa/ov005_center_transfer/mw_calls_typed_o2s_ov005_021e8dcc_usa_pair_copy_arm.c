/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckWiiProduct ov005_021e8dcc_usa_pair_copy
#define IsReceivedCreationValid target_022013c0
#define StampReceivedCreation target_02202a14
#define AreHandlesDoneB target_021ffa80
#define FinishDeliveryProgress target_021e6ec4
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForWiiDelivery gCenterSteps2[129]  /* 021e8e5c */
int IsReceivedCreationValid(CenterScene *scene, int kind);
void StampReceivedCreation(CenterScene *scene, int kind);

/* Step: as CheckReceivedProduct, for a product from the Wii. */
void CheckWiiProduct(CenterScene *scene) {
    scene->deliveryDone = scene->link->dataIn.recv.base.progress;
    if (AreHandlesDoneB(scene, 0, 1, 0) == 0) {
        return;
    }
    if (IsReceivedCreationValid(scene, (int) scene->productKind) == 0) {
        scene->linkFailed = 1;
        return;
    }
    FinishDeliveryProgress(scene);
    StampReceivedCreation(scene, scene->productKind);
    scene->requestStep = kWaitForWiiDelivery;
}
