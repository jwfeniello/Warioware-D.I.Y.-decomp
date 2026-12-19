/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForStoreShelfExit ov005_021f5ec0_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToStoreMenuFromShelf ov005_021f5fd4_usa_m2c_objects_sweep_sp2p4_args
#define ShowWfcMenuAfterStoreShelf ov005_021f6008_usa_m2c_objects_sweep_sp2p4_args
#define PressTryStoreGame ov005_021f6660_usa_m2c_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetPage target_021fbcd8
#define StartCenterFadeIn target_02202800
#define SetCenterStep target_021fc004
#define StopSoundEffect target_02005bb0
#define ResetMenuSoundState target_02005f8c
#define CancelPromptWindow target_020387d4
#define HideFooterButtons target_0220193c
#define StartCenterFadeOut target_0220276c
#define gSound target_020ca010
#define IsStoreStepBlocked target_021fc1f4
/* NAMES END */
#include "wwdiy/center.h"
void StopSoundEffect();
void ResetMenuSoundState();
void CancelPromptWindow();
void SetPage();
void SetCenterStep();
void HideFooterButtons();
void StartCenterFadeOut();
void StartCenterFadeIn();
extern SceneCallback gNoCallback;
extern unsigned char gSound[];
extern SceneCallback gCenterStepShowWfcMenu_4;
extern SceneCallback gCenterStepShowStoreMenu_3;
extern SceneCallback gCenterStepShowStoreMenu_4;
extern SceneCallback gCenterStepTryStoreGame;
int IsStoreStepBlocked();

/* Step of "Please wait!" while the store's shelves are left: closes the
 * window after a second, once nothing runs any more. */
void WaitForStoreShelfExit(CenterScene *scene) {
    if (IsStoreStepBlocked() != 0) {
        return;
    }
    if (scene->timer < 60) {
        return;
    }
    CancelPromptWindow(scene);
    SetCenterStep(scene, 0, gNoCallback);
    StopSoundEffect(scene->soundA, 0xF);
}

/* Behind the dark screen: from the shelves to the store's menu. */
void ReturnToStoreMenuFromShelf(CenterScene *scene) {
    SetPage(scene, gCenterStepShowStoreMenu_3, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* Offline on the shelves: passes through the store's menu (which puts the
 * Center's graphics back) to the Nintendo WFC menu. */
void ShowWfcMenuAfterStoreShelf(CenterScene *scene) {
    SetPage(scene, gCenterStepShowStoreMenu_4, 0);
    StartCenterFadeIn(scene, gNoCallback);
    StartCenterFadeIn(scene, gNoCallback);
    HideFooterButtons(scene);
    SetPage(scene, gCenterStepShowWfcMenu_4, 0);
}

/* "Try this out?" for a game from the store, answered with yes: fades the
 * screens and the music out, then plays it (TryStoreGame). */
void PressTryStoreGame(CenterScene *scene) {
    StartCenterFadeOut(scene, gCenterStepTryStoreGame, 0, 1, 1);
    SetCenterStep(scene, 0, gNoCallback);
    ResetMenuSoundState(gSound, 0x10);
}
