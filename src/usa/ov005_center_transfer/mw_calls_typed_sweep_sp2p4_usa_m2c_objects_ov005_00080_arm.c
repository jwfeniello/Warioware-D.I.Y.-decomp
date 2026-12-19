/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToConnectMenu ov005_021e525c_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToConnectMenuByButton ov005_021e53e0_usa_m2c_objects_sweep_sp2p4_args
#define OpenBoxChoiceAfterSwap ov005_021e55ec_usa_m2c_objects_sweep_sp2p4_args
#define ReturnAfterConnectionEnd ov005_021e5c74_usa_m2c_objects_sweep_sp2p4_both
#define ShowExchangeShelfPage ov005_021e5d84_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToBoxChoice ov005_021e6204_usa_m2c_objects_sweep_sp2p4_args
#define SetPage target_021fbcd8
#define gNoCallback target_020bfc00
#define gCenterStepShowConnectMenu target_02205248
#define gCenterStepShowBoxChoice_2 target_02206078
#define gCenterStepShowConnectMenu_4 target_02206038
#define gCenterStepShowExchangeShelf target_022055c8
#define gCenterStepShowBoxChoice target_02205ff0
#define gSaveManager target_021a2d24
#define gMpMgr target_021a2b34
#define IsMpSessionOff target_0201dc28
#define SlideToPage target_021fbd50
#define StartCenterFadeIn target_02202800
#define WriteSaveAndWait target_0202c25c
#define CanRunStep target_021fc1d8
#define CloseLink target_021ff514
/* NAMES END */
#include "wwdiy/center_calls.h"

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
extern int gSaveManager;
extern int target_021e5c74();              /* ReturnAfterConnectionEnd, below */
extern void *gMpMgr;
int IsMpSessionOff();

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
