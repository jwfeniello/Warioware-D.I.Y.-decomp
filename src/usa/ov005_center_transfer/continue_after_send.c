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
