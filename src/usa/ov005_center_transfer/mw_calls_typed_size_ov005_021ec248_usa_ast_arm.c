/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeCrateOwnerPage ov005_021ec248_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];

/* After an error window: goes on with the choice between own and friends'
 * crates (UpdateCrateOwnerPage) and unlocks the screen. */
void ResumeCrateOwnerPage(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    step.function = gCenterSteps[CENTER_STEP_UPDATE_CRATE_OWNER_PAGE].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_CRATE_OWNER_PAGE].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
}
