/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawObjectNameStep ov012_021e68a4_usa_context
#define FinishMakerSave ov012_021e6800_usa_context
#define RedrawObjectCostStep ov012_021e68d8_usa_context
#define FinishMakerSaveAndQuit ov012_021e6518_usa_context
#define UpdateSavedCreationCopy target_0202b2ec
#define gSaveManager target_021a2d24
#define CancelPromptWindow target_020387d4
#define QuitMaker target_021e662c
#define gWorkCreation target_021b5d24
#define DrawSelectedObjectName_021e7484 target_021e7484
#define ShowMakerObjectCost target_021e85ec
/* NAMES END */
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
