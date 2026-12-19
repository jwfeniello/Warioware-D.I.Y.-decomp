/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToConnectMenuFromWfc ov005_021ea4cc_usa_m2c_objects_sweep_sp2p4_args
#define OpenCrateOwnerPage ov005_021ea814_usa_m2c_objects_sweep_sp2p4_args
#define gSaveRecord2000 target_021a4d24
#define gCenterStepShowConnectMenu target_02205248
#define gCenterStepShowCrateOwnerPage_4 target_02205b98
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define SlideToPage target_021fbd50
#define WriteSaveAndWait target_0202c25c
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
/* NAMES END */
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
