/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowWiiStockingShelfPage ov005_021e8ed8_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToConnectMenuAfterWii ov005_021e8f34_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToWiiMenu ov005_021e9364_usa_m2c_objects_sweep_sp2p4_both
#define ShowConnectMenuPage ov005_021e93ec_usa_m2c_objects_sweep_sp2p4_args
#define CloseWiiShipShelf ov005_021e988c_usa_m2c_objects_sweep_sp2p4_args
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define gCenterStepShowWiiStockingShelf target_022063d8
#define gCenterStepShowConnectMenu target_02205248
#define gCenterStepShowWiiMenu_2 target_02205cd0
#define gCenterStepShowConnectMenu_3 target_02205cc0
#define gCenterStepShowWiiMenu target_02205c78
#define gCenterStepShowConnectMenu_2 target_02205c70
#define OpenWiiShipShelf target_021e8818
#define WaitForWiiProduct target_021e8938
#define gMpMgr target_021a2b34
#define IsMpSessionOff target_0201dc28
#define CloseDelivery target_021fb6cc
#define HideFooterButtons target_0220193c
#define SlideToPage target_021fbd50
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowWiiStockingShelf;
extern SceneCallback gCenterStepShowConnectMenu;
extern SceneCallback gCenterStepShowWiiMenu_2;
extern SceneCallback gCenterStepShowConnectMenu_3;
extern SceneCallback gCenterStepShowWiiMenu;
extern SceneCallback gCenterStepShowConnectMenu_2;
#define kShowWiiStockingShelf gCenterStepShowWiiStockingShelf  /* 021e8f54 */
#define kShowConnectMenu_1 gCenterStepShowConnectMenu  /* 021e4690 */
#define kShowWiiMenu_2 gCenterStepShowWiiMenu_2  /* 021e8498 */
#define kReadWiiAnswer gCenterSteps[421]  /* 021e8a9c */
#define kShowConnectMenu_3 gCenterStepShowConnectMenu_3  /* 021e4690 */
#define kShowWiiMenu_1 gCenterStepShowWiiMenu  /* 021e8498 */
#define kShowConnectMenu_2 gCenterStepShowConnectMenu_2  /* 021e4690 */
 OpenWiiShipShelf();
 WaitForWiiProduct();
extern int gMpMgr;
int IsMpSessionOff();

/* Page changes of the exchange with a Wii, behind a dark screen. */

void ShowWiiStockingShelfPage(CenterScene *scene) {
    CloseDelivery(scene);
    HideFooterButtons(scene);
    SetPage(scene, kShowWiiStockingShelf, 1);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The delivery is off the top screen after a lost connection: slides to the
 * first menu. */
void ReturnToConnectMenuAfterWii(CenterScene *scene) {
    SlideToPage(scene, 0, kShowConnectMenu_1, 0);
}

/* The product from the Wii is stocked: the Wii menu again, and at once the
 * same choice once more (the next product). */
void ReturnToWiiMenu(CenterScene *scene) {
    int choice;

    SetPage(scene, kShowWiiMenu_2, 0);
    choice = scene->wiiChoice;
    switch (choice) {
    case CENTER_WII_SHIP:
        OpenWiiShipShelf(scene);
        break;
    case CENTER_WII_RECEIVE:
        WaitForWiiProduct(scene);
        break;
    }
    scene->requestStep = kReadWiiAnswer;
    CloseDelivery(scene);
    StartCenterFadeIn(scene, gNoCallback);
}

/* Behind the fade: back to the first menu, "Connect with...?". */
void ShowConnectMenuPage(CenterScene *scene) {
    SetPage(scene, kShowConnectMenu_3, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The shelf for shipping has faded out: the Wii menu, or after a lost
 * connection, once the link is closed, the first menu. */
void CloseWiiShipShelf(CenterScene *scene, int lost) {
    if (CanRunStep(scene) == 0) {
        return;
    }
    if ((lost != 0) && (IsMpSessionOff(gMpMgr) == 0)) {
        return;
    }
    if (scene->saveIdle == 0) {
        return;
    }
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    SetPage(scene, kShowWiiMenu_1, 0);
    if (lost != 0) {
        SetPage(scene, kShowConnectMenu_2, 0);
    }
    StartCenterFadeIn(scene, gNoCallback);
}
