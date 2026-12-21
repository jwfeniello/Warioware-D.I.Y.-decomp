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
