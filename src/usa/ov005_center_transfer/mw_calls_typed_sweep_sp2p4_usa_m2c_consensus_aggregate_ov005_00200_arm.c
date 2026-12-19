/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiDelivery ov005_021e8e5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SendWiiStockingResult ov005_021e915c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SendWiiCatalog ov005_021e91b0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SendWiiDone ov005_021e9290_usa_m2c_consensus_sweep_sp2p4_aggregate
#define WaitForWiiDone ov005_021e92d0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReturnToConnectMenuFromShelf ov005_021e9338_usa_m2c_consensus_sweep_sp2p4_aggregate
#define TellWiiProductComes ov005_021e9b08_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SendWiiKind ov005_021e9b50_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SendLinkCommand target_021ff748
#define AreHandlesDoneB target_021ffa80
#define IsCommandOutIdle target_021e8a3c
#define PressShelfBack target_021f9f98
#define IsDeliveryPastEnd target_021fafc0
#define gNoCallback target_020bfc00
#define SendToPartner target_021ff5e0
#define IsWindowOpen target_02202b54
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSendWiiCatalog gCenterSteps[428]  /* 021e91b0 */
#define kWaitForWiiCatalogSent gCenterSteps[427]  /* 021e9228 */
#define kWaitForWiiDone gCenterSteps[425]  /* 021e92d0 */
#define kShowConnectMenuPage gCenterSteps[423]  /* 021e93ec */
#define kSendWiiKind gCenterSteps[405]  /* 021e9b50 */
#define kSendWiiSize gCenterSteps[404]  /* 021e9bb4 */
extern unsigned char target_021c5d28[];    /* the headers LoadShelfHeaders collected */
int IsCommandOutIdle(CenterLink *link);
void PressShelfBack(CenterScene *scene, int keepShelf);

/* Steps of the exchange with a Wii. */

/* Receiving: the carrier has arrived, the window closes. */
void WaitForWiiDelivery(CenterScene *scene) {
    if (IsDeliveryPastEnd(scene) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}

/* Stocked: tells the Wii whether the product was kept, and whether the own
 * catalog, which then follows, has changed. */
void SendWiiStockingResult(CenterScene *scene) {
    unsigned char command;

    command = CENTER_LINK_KEPT_CATALOG;
    if (scene->sendsCatalog == 0) {
        command = CENTER_LINK_KEPT;
    } else if (scene->accepted == 0) {
        command = CENTER_LINK_RETURNED;
    }
    SendLinkCommand(scene, command);
    scene->requestStep = kSendWiiCatalog;
}

/* Step: the Wii has the answer; sends the new catalog after it when the
 * shelf has changed. */
void SendWiiCatalog(CenterScene *scene) {
    if (IsWindowOpen(scene) == 0) {
        return;
    }
    if (AreHandlesDoneB(scene, 1, 0, 1) == 0) {
        return;
    }
    if (scene->sendsCatalog != 0) {
        SendToPartner(scene, 0, target_021c5d28, CENTER_CATALOG_SIZE);
    }
    scene->requestStep = kWaitForWiiCatalogSent;
}

/* The carrier is back; tells the Wii that this is the end. */
void SendWiiDone(CenterScene *scene) {
    if (IsDeliveryPastEnd(scene) == 0) {
        return;
    }
    SendLinkCommand(scene, CENTER_LINK_YES);
    scene->requestStep = kWaitForWiiDone;
}

/* Step: the last command has been sent; the exchange is over. */
void WaitForWiiDone(CenterScene *scene) {
    if (AreHandlesDoneB(scene, 1, 0, 1) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}

/* The connection broke off while stocking: the first menu after the shelf
 * has closed. */
void ReturnToConnectMenuFromShelf(CenterScene *scene) {
    scene->onShelfBack = kShowConnectMenuPage;
    PressShelfBack(scene, 0);
}

/* Shipping: announces a product. */
void TellWiiProductComes(CenterScene *scene) {
    if (IsCommandOutIdle(scene->link) == 0) {
        return;
    }
    SendLinkCommand(scene, CENTER_LINK_SEND);
    scene->requestStep = kSendWiiKind;
}

/* Then its kind. */
void SendWiiKind(CenterScene *scene) {
    if (AreHandlesDoneB(scene, 1, 0, 1) == 0) {
        return;
    }
    scene->productKind = scene->previewKind;
    SendToPartner(scene, 0, &scene->productKind, 4);
    scene->requestStep = kSendWiiSize;
}
