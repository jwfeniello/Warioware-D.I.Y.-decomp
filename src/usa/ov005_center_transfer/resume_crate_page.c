#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];

/* After an error window: goes on with the open crate and unlocks the
 * screen. */
void ResumeCratePage(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    step.function = gCenterSteps[CENTER_STEP_UPDATE_CRATE_PAGE_3].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_CRATE_PAGE_3].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
}
