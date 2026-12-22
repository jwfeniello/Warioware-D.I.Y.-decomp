#include "wwdiy/center.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
void SetPage();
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
    StopMusic(gSound, 0x10);
}
