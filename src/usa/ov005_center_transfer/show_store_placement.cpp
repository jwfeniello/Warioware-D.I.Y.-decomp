#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern int gCenterCrateKind;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetSignalShown(CenterScene *, int, int), ShowHint(CenterScene *, int text, int),
    RunShelfPage(CenterScene *, int picking, int show, int first, int prepare,
                                       SceneCallback placed, SceneCallback, SceneCallback,
                                       SceneCallback, SceneCallback);
}

/* Page function: the player's shelf with the game from the store in the
 * hand ("Decide where to stock this item. Drag it from the hand to the
 * shelf.", 0x070021). */
extern "C" void ShowStorePlacement(CenterScene *scene, int show, int first, u8 prepare) {
    gCenterCrateKind = SAVE_KIND_GAME;
    SetSignalShown(scene, 1, 1);
    /* A copy word by word: the call takes it from there three times. */
    SceneCallback none;
    none.words[0] = gNoCallback.words[0];
    none.words[1] = gNoCallback.words[1];
    RunShelfPage(scene, 0, show, first, prepare,
                                       gCenterSteps[CENTER_STEP_RETURN_TO_STORE_SHELF_FROM_PLACEMENT], none,
                                       none, none, gNoCallback);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x21)), 0);
}
