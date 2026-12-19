/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeStoreShelfAfterReceive ov005_021f6728_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];

/* Receiving a game from the store failed: unlocks the screen and goes on
 * with the shelf. */
void ResumeStoreShelfAfterReceive(CenterScene *scene)
{
    extern void SetCenterStep(CenterScene *, int, SceneCallback);
    SceneCallback step;
    scene->root.flags = (unsigned char)(scene->root.flags & (~SCENE_CONTROL_LOCKED));
    step.function = gCenterSteps2[CENTER_STEP_UPDATE_STORE_SHELF_4 - 512].function;
    step.adjust = gCenterSteps2[CENTER_STEP_UPDATE_STORE_SHELF_4 - 512].adjust - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
}
