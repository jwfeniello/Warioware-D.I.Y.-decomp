/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendProduct ov005_021e6d9c_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define SendRequestedKind ov005_021e7354_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define SendRequestedSlot ov005_021e73bc_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define ReceiveRequestedKind ov005_021e7570_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetSendBuffer target_0220298c
#define CheckSendStopped target_021fffb4
#define CheckProductSlot target_02201464
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define SendToPartner target_021ff5e0
#define ReceiveFromPartner target_021ff694
#define CheckReceiveStopped target_021fffd8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForProductSent gCenterSteps[210]  /* 021e6e64 */
#define kSendRequestedSlot gCenterSteps[361]  /* 021e73bc */
#define kWaitForRequestAnswer gCenterSteps[495]  /* 021e7400 */
#define kLoadRequestedProduct gCenterSteps[493]  /* 021e75dc */
int CheckProductSlot(CenterScene *scene);
void *GetSendBuffer(CenterScene *scene, int kind, int *size);
void SetCreationHeaderChecksum(void *product);
void SetCreationBodyChecksum(void *product);

/* Step, sender: the kind is there; stamps the checksums of the product the
 * loader has read and sends it whole. The answer, whether it was kept,
 * comes back into `accepted`. */
void SendProduct(CenterScene *scene) {
    int size;
    void *product;
    void *data;

    if ((CheckSendStopped(scene) == 0) && (scene->link->dataOut.send.base.state == CENTER_LINK_DONE)) {
        size = 0;
        data = GetSendBuffer(scene, scene->productKind, &size);
        product = GetSendBuffer(scene, scene->productKind, 0);
        SetCreationHeaderChecksum(product);
        SetCreationBodyChecksum(product);
        SendToPartner(scene, 0, data, size);
        scene->deliveryTotal = size;
        ReceiveFromPartner(scene, 0, &scene->accepted, 4);
        scene->requestStep = kWaitForProductSent;
    }
}

/* Step, the one who asks: the slot is there, now the kind. */
void SendRequestedKind(CenterScene *scene) {
    if ((CheckSendStopped(scene) == 0) && (scene->link->dataOut.send.base.state == CENTER_LINK_DONE)) {
        scene->productKind = scene->previewKind;
        SendToPartner(scene, 0, &scene->productKind, 4);
        scene->requestStep = kSendRequestedSlot;
    }
}

/* Step, the one who asks: both are there; waits for the answer. */
void SendRequestedSlot(CenterScene *scene) {
    if ((CheckSendStopped(scene) == 0) && (scene->link->dataOut.send.base.state == CENTER_LINK_DONE)) {
        scene->requestStep = kWaitForRequestAnswer;
    }
}

/* Step, the one who is asked: the slot has come, now the kind. */
void ReceiveRequestedKind(CenterScene *scene) {
    if ((CheckReceiveStopped(scene) == 0) && (scene->link->dataIn.recv.base.state == CENTER_LINK_DONE)) {
        if (CheckProductSlot(scene) == 0) {
            return;
        }
        ReceiveFromPartner(scene, 0, &scene->productKind, 4);
        scene->requestStep = kLoadRequestedProduct;
    }
}
