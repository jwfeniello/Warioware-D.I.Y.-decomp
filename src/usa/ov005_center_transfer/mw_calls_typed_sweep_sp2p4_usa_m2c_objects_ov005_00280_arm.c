/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStorePage ov005_021eb640_usa_m2c_objects_sweep_sp2p4_args
#define OpenCratePage ov005_021ec298_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToWfcMenu ov005_021ec8c4_usa_m2c_objects_sweep_sp2p4_args
#define PressCrateFriendBack ov005_021ecc58_usa_m2c_objects_sweep_sp2p4_args
#define LeaveCrateFriendsOffline ov005_021ecc78_usa_m2c_objects_sweep_sp2p4_args
#define gSaveRecord2000 target_021a4d24
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define gCenterStepShowStoreMenu_5 target_02205ad0
#define gCenterStepShowCratePage_3 target_02205a20
#define gCenterStepStartCrateDoorAnimation_3 target_02205a18
#define gCenterStepShowWfcMenu_7 target_02205a00
#define gCenterStepShowCrateOwnerPage_2 target_022059c0
#define gCenterStepShowWfcMenu_6 target_022059b8
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define SlideToPage target_021fbd50
#define WriteSaveAndWait target_0202c25c
#define SetFooterButton target_0220185c
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowStoreMenu_5;
extern SceneCallback gCenterStepShowCratePage_3;
extern SceneCallback gCenterStepStartCrateDoorAnimation_3;
extern SceneCallback gCenterStepShowWfcMenu_7;
extern SceneCallback gCenterStepShowCrateOwnerPage_2;
extern SceneCallback gCenterStepShowWfcMenu_6;
#define kShowStoreMenu gCenterStepShowStoreMenu_5  /* 021f0da8 */
#define kShowCratePage gCenterStepShowCratePage_3  /* 021ecfc0 */
#define kStartCrateDoorAnimation gCenterStepStartCrateDoorAnimation_3  /* 021ed19c */
#define kShowWfcMenu_2 gCenterStepShowWfcMenu_7  /* 021ea2b8 */
#define kShowCrateOwnerPage gCenterStepShowCrateOwnerPage_2  /* 021eb764 */
#define kShowWfcMenu_1 gCenterStepShowWfcMenu_6  /* 021ea2b8 */
extern int gSaveManager;
extern int gSaveRecord2000;
extern int gSaveManagerHigh;

/* Page changes of the Wi-Fi part, behind a dark screen or by sliding. */

/* The store's page. The first time sets a flag in the save (record +
 * 0x2C9B: the player has been in the store). */
void OpenStorePage(CenterScene *scene) {
    if (((unsigned char *)&gSaveRecord2000)[0xC9B] == 0) {
        ((unsigned char *)&gSaveRecord2000)[0xC9B] = 1U;
        ((signed char *)&gSaveManagerHigh)[0xB08] = 1;
        WriteSaveAndWait(&gSaveManager);
    }
    SetPage(scene, kShowStoreMenu, 1);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The page of a crate. */
void OpenCratePage(CenterScene *scene) {
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 1);
    SetPage(scene, kShowCratePage, 1);
    StartCenterFadeIn(scene, kStartCrateDoorAnimation);
}

/* Behind the fade: back from the crates to the Nintendo WFC menu. */
void ReturnToWfcMenu(CenterScene *scene) {
    SetPage(scene, kShowWfcMenu_2, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* "Back" on the page of friends: to the choice between the own and the
 * friends' crates. */
void PressCrateFriendBack(CenterScene *scene, MenuSprite *button) {
    SlideToPage(scene, button, kShowCrateOwnerPage, 0);
}

/* The connection was lost on the page of friends: slides to the Nintendo
 * WFC menu. */
void LeaveCrateFriendsOffline(CenterScene *scene) {
    SlideToPage(scene, 0, kShowWfcMenu_1, 0);
}
