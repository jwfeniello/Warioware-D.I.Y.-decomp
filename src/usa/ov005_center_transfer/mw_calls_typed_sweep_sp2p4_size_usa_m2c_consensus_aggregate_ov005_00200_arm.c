/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiCatalogSent ov005_021e9228_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define SendWiiProduct ov005_021e9c50_usa_m2c_consensus_sweep_sp2p4_aggregate_s
#define GetSendBuffer target_0220298c
#define AreHandlesDoneB target_021ffa80
#define FinishDeliveryProgress target_021e6ec4
#define SendToPartner target_021ff5e0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSendWiiDone gCenterSteps[426]  /* 021e9290 */
#define kWaitForWiiProductSent gCenterSteps[402]  /* 021e9cd4 */
void *GetSendBuffer(CenterScene *scene, int kind, int *size);

/* Step, after a product from the Wii: waits until the own catalog is
 * sent. */
void WaitForWiiCatalogSent(CenterScene *scene) {
    if (scene->sendsCatalog != 0) {
        scene->deliveryDone = scene->link->dataOut.send.base.progress;
    }
    if (AreHandlesDoneB(scene, 1, 0, 0) == 0) {
        return;
    }
    FinishDeliveryProgress(scene);
    scene->requestStep = kSendWiiDone;
}

/* Step, shipping: the Wii knows kind and size; sends the product. */
void SendWiiProduct(CenterScene *scene) {
    int size;
    void *data;

    if (AreHandlesDoneB(scene, 1, 0, 0) != 0) {
        size = 0;
        data = GetSendBuffer(scene, scene->productKind, &size);
        scene->deliveryTotal = size;
        SendToPartner(scene, 0, data, size);
        scene->requestStep = kWaitForWiiProductSent;
    }
}
