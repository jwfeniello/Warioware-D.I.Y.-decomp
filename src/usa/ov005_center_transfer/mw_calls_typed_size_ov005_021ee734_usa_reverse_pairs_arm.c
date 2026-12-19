/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshCrateAfterDelete ov005_021ee734_usa_reverse_pairs
#define PlaySoundEffect target_02005ba4
#define UpdateCrateButtons target_021ed7dc
#define ShowCase target_02201e48
#define UpdateNote target_02202f1c
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
void PlaySoundEffect(void *, int);
void UpdateCrateButtons(CenterScene *);
void target_021eda80(CenterScene *, int, int); /* DrawCrateItems */
void ShowCase(CenterScene *, int, int, unsigned int);
void UpdateNote(CenterScene *, int);

/* After "Crate is now empty.": draws the crate again without the product and
 * goes on with its step. */
void RefreshCrateAfterDelete(CenterScene *scene) {
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;

    target_021eda80(scene, 1, 0);
    UpdateCrateButtons(scene);
    PlaySoundEffect(scene->soundB, 0x24);
    ShowCase(scene, 0, 0, 0U);
    UpdateNote(scene, 0);
    step = gCenterSteps[CENTER_STEP_UPDATE_CRATE_PAGE];
    step.adjust = step.adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags & ~SCENE_CONTROL_LOCKED);
}
