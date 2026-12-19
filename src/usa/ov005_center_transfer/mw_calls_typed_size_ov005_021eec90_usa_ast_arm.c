/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeCratePageB ov005_021eec90_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];

/* Receiving from a crate failed: unlocks the screen and goes on with the
 * open crate. */
void ResumeCratePageB(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
    step.function = gCenterSteps2[CENTER_STEP_UPDATE_CRATE_PAGE_4 - 512].function;
    step.adjust = gCenterSteps2[CENTER_STEP_UPDATE_CRATE_PAGE_4 - 512].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
}
