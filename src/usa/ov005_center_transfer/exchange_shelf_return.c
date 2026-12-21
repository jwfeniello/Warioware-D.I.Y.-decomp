#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepWaitForRefusalSent;
extern SceneCallback gCenterStepStartRequestQuestion;
#define kWaitForRefusalSent gCenterStepWaitForRefusalSent  /* 021e7a28 */
#define kStartRequestQuestion gCenterStepStartRequestQuestion  /* 021e7710 */
 ChangeShelfTab();
 FadeFromShelf();
 ResumeExchangeShelf();
 FadeBackToShelf();
int IsWindowClosed();

/* Thin steps and button handlers of the exchange. */

/* "Transmitting..." closed after a product given on request. */
void ReturnToShelfAfterGiving(void) {
    FadeBackToShelf();
}

/* "Send {11}?" answered no: refuses the partner's request. */
void RefuseRequest(CenterScene *scene) {
    scene->shelfActive = 1;
    SendLinkCommand(scene, CENTER_LINK_NO);
    scene->root.flags |= SCENE_CONTROL_LOCKED;
    StartLinkStep(scene, kWaitForRefusalSent);
}

/* The delivery has left the top screen: shows the room and the shelf as it
 * was again. */
void ReopenExchangeShelf(CenterScene *scene) {
    SetTopScreen(scene, 1);
    RememberShelfSelection(scene);
    OpenShelf(scene, 0, scene->sending, scene->shelfKind, scene->shelfSlot);
    ResumeExchangeShelf(scene);
}

/* Step: the product wanted is loaded and no window is open any more; fades
 * to the shelf that shows it. */
void ShowRequestedProduct(CenterScene *scene) {
    if (IsWindowClosed(scene) == 0) {
        return;
    }
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    FadeFromShelf(scene, kStartRequestQuestion);
}

/* The tab "Comics". */
void SelectComicsTab(CenterScene *scene, int tab) {
    ChangeShelfTab(scene, tab, SAVE_KIND_COMIC);
}

/* "You couldn't receive {11}." closed. */
void ResumeExchangeShelfStep(void) {
    ResumeExchangeShelf();
}
