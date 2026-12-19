/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeStoreMenu ov005_021f1718_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];

/* Goes on with the store's menu and unlocks the screen. */
void ResumeStoreMenu(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    step.function = gCenterSteps[CENTER_STEP_UPDATE_STORE_MENU].function;
    step.adjust = gCenterSteps[CENTER_STEP_UPDATE_STORE_MENU].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
}
