#include "wwdiy/center.h"
#include "wwdiy/decls/main_system.h"
extern SceneCallback gCenterSteps[];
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
