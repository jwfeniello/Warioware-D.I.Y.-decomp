typedef int s32;
#include "wwdiy/microgame_maker.h"

s32 UpdateSavedCreationCopy();
s32 CancelPromptWindow();
s32 QuitMaker();
s32 DrawSelectedObjectName_021e7484();
s32 ShowMakerObjectCost();
extern signed char target_0219f010[];   /* [0xD3]: probably "busy", set while a song preview or the saving window runs */
extern s32 gSaveManager;
extern s32 gWorkCreation;  /* gSaveManager.workBuffers[1] */
extern s32 gMakerArtItem;

/* Animation callback: for an object, redraws its name, then turns the
 * control's animation back on. */
void RedrawObjectNameStep(MicrogameMaker *scene, MakerList *control) {
    if (gMakerArtItem == MAKER_ART_BACKGROUND) {
        return;
    }
    DrawSelectedObjectName_021e7484(scene);
    control->flags2C = ((control->flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* Hides the prompt and copies workBuffers[1] back from the save data
 * (UpdateSavedCreationCopy, slot 0). */
void FinishMakerSave(MicrogameMaker *scene) {
    CancelPromptWindow(scene);
    target_0219f010[0xD3] = 0;
    UpdateSavedCreationCopy(&gSaveManager, &gWorkCreation, 0);
}

/* Animation callback: for an object, redraws the capacity digits, then
 * turns the control's animation back on. */
void RedrawObjectCostStep(MicrogameMaker *scene, MakerList *control) {
    if (gMakerArtItem == MAKER_ART_BACKGROUND) {
        return;
    }
    ShowMakerObjectCost(scene);
    control->flags2C = ((control->flags2C & ~MAKER_ACTIVE) | MAKER_ACTIVE);
}

/* FinishMakerSave, then QuitMaker. */
void FinishMakerSaveAndQuit(MicrogameMaker *scene) {
    CancelPromptWindow(scene);
    target_0219f010[0xD3] = 0;
    UpdateSavedCreationCopy(&gSaveManager, &gWorkCreation, 0);
    QuitMaker(scene);
}
