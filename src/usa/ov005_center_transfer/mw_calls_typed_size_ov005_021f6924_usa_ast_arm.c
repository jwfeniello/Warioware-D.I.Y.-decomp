/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeStoreShelfAfterBio ov005_021f6924_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];

/* The download of a bio failed: unlocks the screen and goes on with the
 * store's shelf. */
void ResumeStoreShelfAfterBio(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
    step.function = gCenterSteps[CENTER_STEP_UPDATE_STORE_SHELF].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_STORE_SHELF].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
}
