/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressStoreGames ov005_021f1474_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define PressStoreChallenge ov005_021f14b0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define UpdateStoreMenuOk target_021f1550
#define ShowStoreMenuHelp target_021f15f4
#define SelectControl target_02201b00
/* NAMES END */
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
