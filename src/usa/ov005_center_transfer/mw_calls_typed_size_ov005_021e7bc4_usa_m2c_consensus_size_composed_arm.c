/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveProduct ov005_021e7bc4_usa_m2c_consensus_size_composed
#define GetReceiveBuffer target_02202904
#define CheckReceiveStopped target_021fffd8
#define CheckProductKind target_0220139c
#define ReceiveFromPartner target_021ff694
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kCheckReceivedProduct gCenterSteps[477]  /* 021e7c58 */
void *GetReceiveBuffer(CenterScene *scene, int kind, int *size);

/* Step, receiver: the kind is known; receives the product into the transfer
 * buffer. */
void ReceiveProduct(CenterScene *scene) {
    struct {
        int size;
    } frame;                                   /* a struct: a plain int is placed differently */
    if ((CheckReceiveStopped(scene) == 0) && (scene->link->dataIn.recv.base.state == CENTER_LINK_DONE)) {
        if (CheckProductKind(scene) != 0) {
            frame.size = 0;
            ReceiveFromPartner(scene, 0, GetReceiveBuffer(scene, scene->productKind, &frame.size), frame.size);
            scene->deliveryTotal = frame.size;
            scene->requestStep = kCheckReceivedProduct;
        }
    }
}
