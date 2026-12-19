/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressBioBack ov005_021f6c4c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define PressFriendRosterBack ov005_021f7f50_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetFooterButton target_0220185c
#define gNoCallback target_020bfc00
#define SaveFriendRoster target_021f8284
#define SetBoardScreen target_021fa784
#define SetCenterStep target_021fc004_a1051944562
#define StartCenterFadeOut target_0220276c_a1051944562
#define SlideToPage target_021fbd50_a1051944562
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepShowWfcMenu_2;
extern SceneCallback gCenterStepReturnToStoreShelfFromBio;
void SaveFriendRoster(CenterScene *);
void SetBoardScreen(CenterScene *, unsigned int);
void SetFooterButton(CenterScene *, int, int, int);

/* The back button of the Big Name Bio. */
void PressBioBack(CenterScene *scene) {
    extern void SetCenterStep();
    extern void StartCenterFadeOut();
    int bottomScreen;
    int topScreen;

    topScreen = 0;
    bottomScreen = 1;
    StartCenterFadeOut(scene, gCenterStepReturnToStoreShelfFromBio, 1U, topScreen, bottomScreen);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The back button of the friend roster: saves the changes, slides the
 * friend code's board out and goes back to the Nintendo WFC menu. */
void PressFriendRosterBack(CenterScene *scene, MenuSprite *button) {
    extern void SlideToPage();
    int first;

    SaveFriendRoster(scene);
    SetBoardScreen(scene, CENTER_LAYOUT_PAPER3);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
    /* motion + 8, bit 0: the animation's direction (SetMotionReverse) */
    scene->noticeList.motion[8] = (unsigned char)(scene->noticeList.motion[8] & ~1);
    first = 0;
    SlideToPage(scene, button, gCenterStepShowWfcMenu_2, first);
}
