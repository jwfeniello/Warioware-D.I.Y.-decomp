#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_wireless.h"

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
