/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForDelivery ov005_021e7cec_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SaveStocking ov005_021e80bc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReturnAfterStocking ov005_021e8424_usa_m2c_consensus_sweep_sp2p4_aggregate
#define TellWiiReady ov005_021e89f4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define WaitForReadySent ov005_021e8a5c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReceiveWiiKind ov005_021e8b48_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ReceiveWiiSize ov005_021e8b84_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gCenterStepSendStockingResult target_02205e40
#define IsCommandOutIdle target_021e8a3c
#define ReturnToExchangeShelf target_021e68d8
#define SaveShelfThen target_021fc4c8
#define gNoCallback target_020bfc00
#define SetFooterButton target_0220185c
#define AreHandlesDoneB target_021ffa80
#define ReceiveFromPartner target_021ff694
#define IsDeliveryPastEnd target_021fafc0
#define CloseDelivery target_021fb6cc
#define SendLinkCommand target_021ff748
#define CheckProductKind target_0220139c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepSendStockingResult;
#define kSendStockingResult gCenterStepSendStockingResult  /* 021e8130 */
#define kLeaveExchangeShelf gCenterSteps[459]  /* 021e62a4 */
#define kWaitForReadySent gCenterSteps2[49]  /* 021e8a5c */
#define kReadWiiAnswer gCenterSteps2[72]  /* 021e8a9c */
#define kReceiveWiiSize gCenterSteps2[90]  /* 021e8b84 */
#define kWaitForWiiHeader gCenterSteps2[98]  /* 021e8bec */
int IsCommandOutIdle(CenterLink *link);
void ReturnToExchangeShelf(CenterScene *scene);
void SaveShelfThen(CenterScene *scene, int kind, SceneCallback done);

/* Steps of the two exchanges, with another DS and with a Wii. */

/* Receiver: the carrier has reached this side; the window closes. */
void WaitForDelivery(CenterScene *scene) {
    if (IsDeliveryPastEnd(scene) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}

/* Receiver: the product has its place; saves the shelf ("Saving") and then
 * tells the sender. */
void SaveStocking(CenterScene *scene) {
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    scene->requestStep = gNoCallback;
    SaveShelfThen(scene, scene->productKind, kSendStockingResult);
}

/* Receiver: the shelf has faded out after stocking; the exchange goes on. */
void ReturnAfterStocking(CenterScene *scene) {
    CloseDelivery(scene);
    scene->footerCallbacks[CENTER_BUTTON_BACK] = kLeaveExchangeShelf;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 1);
    ReturnToExchangeShelf(scene);
}

/* "Awaiting input from Wii.": tells the Wii that this DS wants to receive. */
void TellWiiReady(CenterScene *scene) {
    if (IsCommandOutIdle(scene->link) == 0) {
        return;
    }
    SendLinkCommand(scene, CENTER_LINK_RECEIVE_WII);
    scene->requestStep = kWaitForReadySent;
}

/* The Wii has it; now its answer. */
void WaitForReadySent(CenterScene *scene) {
    if (AreHandlesDoneB(scene, 1, 0, 1) == 0) {
        return;
    }
    scene->requestStep = kReadWiiAnswer;
}

/* The Wii sends a product: first its kind. */
void ReceiveWiiKind(CenterScene *scene) {
    ReceiveFromPartner(scene, 0, &scene->productKind, 4);
    scene->requestStep = kReceiveWiiSize;
}

/* Then how many bytes it takes. */
void ReceiveWiiSize(CenterScene *scene) {
    if (AreHandlesDoneB(scene, 0, 1, 0) == 0) {
        return;
    }
    if (CheckProductKind(scene) == 0) {
        return;
    }
    ReceiveFromPartner(scene, 0, &scene->productSpace, 4);
    scene->requestStep = kWaitForWiiHeader;
}
