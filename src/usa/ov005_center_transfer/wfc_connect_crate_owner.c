#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowConnectMenu;
extern SceneCallback gCenterStepShowCrateOwnerPage_4;
#define kShowConnectMenu gCenterStepShowConnectMenu  /* 021e4690 */
#define kShowCrateOwnerPage gCenterStepShowCrateOwnerPage_4  /* 021eb764 */
extern int gSaveManager;
extern int gSaveRecord2000;
extern int gSaveManagerHigh;

/* "Back" in the Wi-Fi menu: slides to the first menu. */
void ReturnToConnectMenuFromWfc(CenterScene *scene, MenuSprite *button) {
    SlideToPage(scene, button, kShowConnectMenu, 0);
}

/* Connected: opens the Warehouse menu. The first time sets a flag in the
 * save (record + 0x2C98: the player has been in the Warehouse). */
void OpenCrateOwnerPage(CenterScene *scene) {
    if (((unsigned char *)&gSaveRecord2000)[0xC98] == 0) {
        ((unsigned char *)&gSaveRecord2000)[0xC98] = 1U;
        ((signed char *)&gSaveManagerHigh)[0xB08] = 1;
        WriteSaveAndWait(&gSaveManager);
    }
    SetPage(scene, kShowCrateOwnerPage, 1);
    StartCenterFadeIn(scene, gNoCallback);
}
