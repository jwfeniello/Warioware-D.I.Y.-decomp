/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWfcMenuAfterCrate ov005_021ee34c_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToCrateOwnerPage ov005_021ee398_usa_m2c_objects_sweep_sp2p4_args
#define OpenCrateShipShelf ov005_021ee3dc_usa_m2c_objects_sweep_sp2p4_args
#define PressTryCrateItem ov005_021eebc0_usa_m2c_objects_sweep_sp2p4_args
#define OpenCratePlacement ov005_021eecdc_usa_m2c_objects_sweep_sp2p4_args
#define SetFooterButton target_0220185c
#define gNoCallback target_020bfc00
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define ChangePageFromCrate target_021ee264
#define ReplaceStep target_021fc664
#define ResetMenuSoundState target_02005f8c
#define CloseDelivery target_021fb6cc
#define SetCenterStep target_021fc004
#define HideFooterButtons target_0220193c
#define StartCenterFadeOut target_0220276c
#define UpdateNote target_02202f1c
#define gSound target_020ca010
/* NAMES END */
#include "wwdiy/center.h"
void ResetMenuSoundState();
void CloseDelivery();
void SetPage();
void SetCenterStep();
void SetFooterButton();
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
    ResetMenuSoundState(gSound, 0x10);
}

/* Behind the dark screen: opens the shelf to put the product received from
 * a crate on it. */
void OpenCratePlacement(CenterScene *scene) {
    UpdateNote(scene, 0);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowCratePlacement, 1);
    StartCenterFadeIn(scene, gNoCallback);
}
