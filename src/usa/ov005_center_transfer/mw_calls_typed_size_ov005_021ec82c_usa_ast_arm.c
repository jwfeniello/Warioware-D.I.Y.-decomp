/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeCrateOwnerPageB ov005_021ec82c_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];

/* Goes on with the choice between own and friends' crates
 * (UpdateCrateOwnerPage) and unlocks the screen; a copy of
 * ResumeCrateOwnerPage for another caller. */
void ResumeCrateOwnerPageB(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    step.function = gCenterSteps[CENTER_STEP_UPDATE_CRATE_OWNER_PAGE_2].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_CRATE_OWNER_PAGE_2].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
}
