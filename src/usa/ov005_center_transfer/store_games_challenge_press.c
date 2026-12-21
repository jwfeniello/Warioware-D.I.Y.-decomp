#include "wwdiy/center.h"
extern SceneCallback gCenterStepResetStoreMenuChoice;
void UpdateStoreMenuOk();
void ShowStoreMenuHelp();
void SelectControl();

/* "Games" in the store's menu was pressed. */
void PressStoreGames(CenterScene *scene, MenuSprite *button) {
    scene->storeChoice = 0;
    SelectControl(scene, (void *)button, gCenterStepResetStoreMenuChoice);
    ShowStoreMenuHelp(scene);
    UpdateStoreMenuOk(scene, 0);
}

/* "Design Challenge" in the store's menu was pressed. */
void PressStoreChallenge(CenterScene *scene, MenuSprite *button) {
    scene->storeChoice = 1;
    SelectControl(scene, (void *)button, gCenterStepResetStoreMenuChoice);
    ShowStoreMenuHelp(scene);
    UpdateStoreMenuOk(scene, 0);
}
