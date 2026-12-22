#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_wireless.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowConnectMenu;
extern SceneCallback gCenterStepShowBoxChoice_2;
extern SceneCallback gCenterStepShowConnectMenu_4;
extern SceneCallback gCenterStepShowExchangeShelf;
extern SceneCallback gCenterStepShowBoxChoice;
#define kShowConnectMenu_1 gCenterStepShowConnectMenu  /* 021e4690 */
#define kShowBoxChoice_2 gCenterStepShowBoxChoice_2  /* 021e5630 */
#define kShowConnectMenu_2 gCenterStepShowConnectMenu_4  /* 021e4690 */
#define kShowExchangeShelf gCenterStepShowExchangeShelf  /* 021e5ddc */
#define kShowBoxChoice_1 gCenterStepShowBoxChoice  /* 021e5630 */
extern int target_021e5c74();              /* ReturnAfterConnectionEnd, below */

/* Slides back to the first menu. */
void ReturnToConnectMenu(CenterScene *scene) {
    SlideToPage(scene, 0, kShowConnectMenu_1, 0);
}

/* The same for the "Back" button of the partner list. */
void ReturnToConnectMenuByButton(CenterScene *scene, MenuSprite *button) {
    SlideToPage(scene, button, kShowConnectMenu_1, 0);
}

/* The catalogs are exchanged and the screen is dark: saves the counter and
 * opens the box choice. */
void OpenBoxChoiceAfterSwap(CenterScene *scene) {
    WriteSaveAndWait(&gSaveManager);
    SetPage(scene, kShowBoxChoice_2, 1);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The connection has ended behind the dark screen: the first menu. */
void ReturnAfterConnectionEnd(CenterScene *scene) {
    scene->requestStep = gNoCallback;
    SetPage(scene, kShowConnectMenu_2, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The box choice has faded out: the shelf. */
void ShowExchangeShelfPage(CenterScene *scene) {
    SetPage(scene, kShowExchangeShelf, 1);
}

/* The shelf has faded out: waits for the loader, then opens the box choice.
 * After a lost connection it also waits for the link to close and goes on
 * to the first menu. */
void ReturnToBoxChoice(CenterScene *scene, int lost) {
    if (CanRunStep(scene) == 0) {
        return;
    }
    if (lost != 0) {
        CloseLink(scene, 0);
        if (IsMpSessionOff(gMpMgr) == 0) {
            return;
        }
    }
    if (scene->saveIdle == 0) {
        return;
    }
    SetPage(scene, kShowBoxChoice_1, 0);
    if (lost == 0) {
        return;
    }
    target_021e5c74(scene);
}
