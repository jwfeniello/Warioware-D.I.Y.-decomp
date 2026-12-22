#include "wwdiy/center.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
void CloseDelivery();
void SetPage();
void HideFooterButtons();
void StartCenterFadeOut();
void StartCenterFadeIn();
void UpdateNote();
extern SceneCallback gNoCallback;
extern unsigned char gSound[];
extern SceneCallback gCenterStepShowWfcMenu;
extern SceneCallback gCenterStepShowCratePlacement;
extern SceneCallback gCenterStepShowCrateShipShelf;
extern SceneCallback gCenterStepShowCrateOwnerPage;
extern SceneCallback gCenterStepReturnToCrateOwnerPage;
extern SceneCallback gCenterStepShowWfcMenuAfterCrate;
extern SceneCallback gCenterStepTryCrateItem;
extern int ChangePageFromCrate();
int ReplaceStep();

/* After the connection was lost in an open crate, once the save manager is
 * idle: shows the Nintendo WFC menu. */
void ShowWfcMenuAfterCrate(CenterScene *scene) {
    if ((ReplaceStep(scene, gCenterStepShowWfcMenuAfterCrate) != 0) &&
        (scene->saveIdle != 0)) {
        CloseDelivery(scene);
        ChangePageFromCrate(scene, gCenterStepShowWfcMenu);
    }
}

/* Back to the choice between own and friends' crates, once the save manager
 * is idle. */
void ReturnToCrateOwnerPage(CenterScene *scene) {
    if ((ReplaceStep(scene, gCenterStepReturnToCrateOwnerPage) != 0) &&
        (scene->saveIdle != 0)) {
        ChangePageFromCrate(scene, gCenterStepShowCrateOwnerPage);
    }
}

/* "Ship" in the player's own crate, behind the dark screen: opens the shelf
 * to choose the product. */
void OpenCrateShipShelf(CenterScene *scene) {
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
    SetFooterButton(scene, CENTER_BUTTON_SHIP, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_RECEIVE, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 1);
    SetPage(scene, gCenterStepShowCrateShipShelf, 1);
    StartCenterFadeIn(scene, gNoCallback);
}

/* "Try this out?" answered with yes: fades both screens and the music out,
 * then plays the product (TryCrateItem). */
void PressTryCrateItem(CenterScene *scene) {
    StartCenterFadeOut(scene, gCenterStepTryCrateItem, 0, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
    StopMusic(gSound, 0x10);
}

/* Behind the dark screen: opens the shelf to put the product received from
 * a crate on it. */
void OpenCratePlacement(CenterScene *scene) {
    UpdateNote(scene, 0);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowCratePlacement, 1);
    StartCenterFadeIn(scene, gNoCallback);
}
