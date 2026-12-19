/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToShelfAfterGiving ov005_021e7a1c_usa_m2c
#define RefuseRequest ov005_021e79d8_usa_m2c
#define ReopenExchangeShelf ov005_021e71cc_usa_m2c
#define ShowRequestedProduct ov005_021e76d0_usa_m2c
#define SelectComicsTab ov005_021e65fc_usa_m2c
#define ResumeExchangeShelfStep ov005_021e7564_usa_m2c
#define ResumeExchangeShelf target_021e6860
#define gCenterStepWaitForRefusalSent target_02205eb8
#define gCenterStepStartRequestQuestion target_02205ef0
#define ChangeShelfTab target_021e660c
#define FadeFromShelf target_021e67f0
#define FadeBackToShelf target_021e7a48
#define IsWindowClosed target_02202b90
#define SendLinkCommand target_021ff748
#define StartLinkStep target_021fc26c
#define SetTopScreen target_021fa5b0
#define RememberShelfSelection target_021fce5c
#define OpenShelf target_021fcbf4
/* NAMES END */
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
