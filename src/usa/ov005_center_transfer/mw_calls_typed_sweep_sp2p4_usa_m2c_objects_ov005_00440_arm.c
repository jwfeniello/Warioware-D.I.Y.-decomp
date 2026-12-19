/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToStoreMenuFromChallenge ov005_021f1b8c_usa_m2c_objects_sweep_sp2p4_args
#define ShowWfcMenuAfterChallenge ov005_021f1bc0_usa_m2c_objects_sweep_sp2p4_args
#define ShowChallengeShelf ov005_021f2088_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToChallengeFromShelf ov005_021f2230_usa_m2c_objects_sweep_sp2p4_args
#define ShowWfcMenuAfterChallengeShelf ov005_021f2260_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToChallengeAfterEntry ov005_021f2290_usa_m2c_objects_sweep_sp2p4_args
#define SetPage target_021fbcd8
#define gNoCallback target_020bfc00
#define LoadStoreGraphics target_021ef884
#define StartCenterFadeIn target_02202800
#define RunShelfPage target_021f9d50
#define ShowHint target_021fc71c
#define HideFooterButtons target_0220193c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/center.h"
void LoadStoreGraphics();
void RunShelfPage();
void SetPage();
void ShowHint();
void HideFooterButtons();
void StartCenterFadeIn();
extern SceneCallback gNoCallback;
extern unsigned char gMessageBank[];
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepShowWfcMenu_3;
extern SceneCallback gCenterStepShowChallengePage;
extern SceneCallback gCenterStepShowChallengePage_2;
extern SceneCallback gCenterStepShowStoreMenu;
extern SceneCallback gCenterStepShowStoreMenu_2;
extern SceneCallback gCenterStepShowWfcMenu_4;
extern int gCenterCrateKind;
int GetMessageString();

/* Behind the dark screen: from the challenge's page to the store's menu. */
void ReturnToStoreMenuFromChallenge(CenterScene *scene) {
    SetPage(scene, gCenterStepShowStoreMenu_2, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* Offline on the challenge's page: passes through the store's menu (which
 * puts the Center's graphics back) to the Nintendo WFC menu. */
void ShowWfcMenuAfterChallenge(CenterScene *scene) {
    SetPage(scene, gCenterStepShowStoreMenu, 0);
    StartCenterFadeIn(scene, gNoCallback);
    StartCenterFadeIn(scene, gNoCallback);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowWfcMenu_4, 0);
}

/* Page function: the shelf of games, to choose one for the challenge
 * ("Select a game to enter. You can only send games that you have made.",
 * 0x07002c). */
void ShowChallengeShelf(CenterScene *scene, int show, int first, int prepare) {
    gCenterCrateKind = SAVE_KIND_GAME;
    RunShelfPage(scene, 1, show, first, prepare,
                                       gCenterSteps[CENTER_STEP_RETURN_TO_CHALLENGE_FROM_SHELF], gNoCallback,
                                       gCenterSteps[CENTER_STEP_SHOW_WFC_MENU_AFTER_CHALLENGE_SHELF],
                                       gCenterSteps[CENTER_STEP_RETURN_TO_CHALLENGE_AFTER_ENTRY],
                                       gCenterSteps[CENTER_STEP_PRESS_ENTER_GAME]);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x2C)), 0);
}

/* The shelf was left with "Back": the store's graphics and the challenge's
 * page again. */
void ReturnToChallengeFromShelf(CenterScene *scene) {
    LoadStoreGraphics(scene, 1, 0);
    SetPage(scene, gCenterStepShowChallengePage_2, 0);
}

/* The shelf was left offline: the Center's graphics and the Nintendo WFC
 * menu. */
void ShowWfcMenuAfterChallengeShelf(CenterScene *scene) {
    LoadStoreGraphics(scene, 0, 0);
    SetPage(scene, gCenterStepShowWfcMenu_3, 0);
}

/* The shelf was closed after the entry was sent (or failed): the
 * challenge's page again. */
void ReturnToChallengeAfterEntry(CenterScene *scene) {
    LoadStoreGraphics(scene, 1, 0);
    SetPage(scene, gCenterStepShowChallengePage, 0);
}
