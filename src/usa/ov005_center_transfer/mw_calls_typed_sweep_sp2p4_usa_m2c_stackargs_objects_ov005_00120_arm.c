/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ContinueAfterSend ov005_021e7140_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define ContinueAfterSendRefused ov005_021e719c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ContinueAfterPartnerWasFirst ov005_021e731c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StartRequestQuestion ov005_021e7710_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowPartnerWasFirst target_021e7218
#define EndDelivery target_021faf08
#define gCenterStepReopenExchangeShelf target_02205f30
#define gCenterStepAskToGiveProduct target_02205ee8
#define FadeBackToShelf target_021e7a48
#define gNoCallback target_020bfc00
#define StartPlainStep target_021fc0dc
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReopenExchangeShelf;
extern SceneCallback gCenterStepAskToGiveProduct;
#define kReopenExchangeShelf gCenterStepReopenExchangeShelf  /* 021e71cc */
#define kAskToGiveProduct gCenterStepAskToGiveProduct  /* 021e7728 */
void ShowPartnerWasFirst(CenterScene *scene);
void FadeBackToShelf(CenterScene *scene);

/* Where an exchange goes on when a prompt window has closed. All three look
 * first whether the partner's own command came "one step ahead"
 * (requestOpen still set); otherwise the delivery leaves the top screen and
 * the shelf comes back. */

/* After "The product reached its destination!" or "... was returned." A
 * product given on request leads back to the shelf with a fade. */
void ContinueAfterSend(CenterScene *scene) {
    scene->requestStep = gNoCallback;
    if (scene->answeringRequest != 0) {
        FadeBackToShelf(scene);
        return;
    }
    if (scene->requestOpen != 0) {
        ShowPartnerWasFirst(scene);
        return;
    }
    EndDelivery(scene, kReopenExchangeShelf);
}

/* "Transmitting..." closed before anything was sent. */
void ContinueAfterSendRefused(CenterScene *scene) {
    if (scene->requestOpen != 0) {
        ShowPartnerWasFirst(scene);
        return;
    }
    EndDelivery(scene, kReopenExchangeShelf);
}

/* After "You received a shipment from {0} just one step ahead!" */
void ContinueAfterPartnerWasFirst(CenterScene *scene) {
    scene->partnerWasFirst = 0;
    if (scene->requestOpen != 0) {
        ShowPartnerWasFirst(scene);
        return;
    }
    EndDelivery(scene, kReopenExchangeShelf);
}

/* The shelf has faded out because the partner wants a product of it. */
void StartRequestQuestion(CenterScene *scene) {
    StartPlainStep(scene, kAskToGiveProduct);
}
