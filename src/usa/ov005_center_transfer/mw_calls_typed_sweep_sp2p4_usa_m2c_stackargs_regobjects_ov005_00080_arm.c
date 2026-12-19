/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWiiMenu ov005_021e51f0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define EndConnection ov005_021e5c08_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenExchangeShelf ov005_021e5d38_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define StopExchange ov005_021e61b4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define LeaveExchangeShelf ov005_021e62a4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define gNoCallback target_020bfc00
#define gCenterStepShowWiiMenu_3 target_022060d0
#define gCenterStepWaitForConnectionEnd target_02206048
#define gCenterStepShowExchangeShelfPage target_022056a8
#define gCenterStepStartReturnAfterLoss target_02205ff8
#define gCenterStepStartReturnToBoxChoice target_02205fe8
#define SlideToPage target_021fbd50_a1051944562
#define SetFooterButton target_0220185c
#define StopWatchingLink target_021fff00
#define SetBoardScreen target_021fa784
#define CloseLink target_021ff514
#define ShowCase target_02201e48
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepShowWiiMenu_3;
extern SceneCallback gCenterStepWaitForConnectionEnd;
extern SceneCallback gCenterStepShowExchangeShelfPage;
extern SceneCallback gCenterStepStartReturnAfterLoss;
extern SceneCallback gCenterStepStartReturnToBoxChoice;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
extern void SlideToPage(CenterScene *scene, MenuSprite *button, SceneCallback page, int enter);
#define kShowWiiMenu gCenterStepShowWiiMenu_3  /* 021e8498 */
#define kWaitForConnectionEnd gCenterStepWaitForConnectionEnd  /* 021e5c5c */
#define kShowExchangeShelfPage gCenterStepShowExchangeShelfPage  /* 021e5d84 */
#define kStartReturnAfterLoss gCenterStepStartReturnAfterLoss  /* 021e6340 */
#define kStartReturnToBoxChoice gCenterStepStartReturnToBoxChoice  /* 021e6304 */

/* "OK" of "Found a Wii!": slides to the Wii menu. */
void OpenWiiMenu(CenterScene *scene) {
    StopWatchingLink(scene);
    SetBoardScreen(scene, 2);
    SetFooterButton(scene, CENTER_BUTTON_LEAVE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_NOTICE, 0, 0);
    SlideToPage(scene, 0, kShowWiiMenu, 1);
}

/* "End connection with {0}?" answered yes. */
void EndConnection(CenterScene *scene) {
    CloseLink(scene, 0);
    StartCenterFadeOut(scene, kWaitForConnectionEnd, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "OK" in the box choice, "Send" or "View": fades to the shelf. */
void OpenExchangeShelf(CenterScene *scene) {
    StartCenterFadeOut(scene, kShowExchangeShelfPage, 0U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* Link guard of the exchange: fades out and returns to the first menu. */
void StopExchange(CenterScene *scene) {
    scene->shelfActive = 1;
    StartCenterFadeOut(scene, kStartReturnAfterLoss, 1U, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
}

/* "Back" on the exchange shelf: fades to the box choice. */
void LeaveExchangeShelf(CenterScene *scene) {
    ShowCase(scene, 0, 0, 0);
    StartCenterFadeOut(scene, kStartReturnToBoxChoice, 0U, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
