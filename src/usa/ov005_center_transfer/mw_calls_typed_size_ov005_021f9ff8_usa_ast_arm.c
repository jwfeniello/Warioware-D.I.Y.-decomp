/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLeaveShelf ov005_021f9ff8_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gCenterSteps[];

/* The screen has faded out after Back on the shelf page: leave it in the next
 * step (LeaveShelf), with the controls locked. */
void StartLeaveShelf(CenterScene *scene)
{
  extern void SetCenterStep(CenterScene *, int, SceneCallback);
  SceneCallback step;
  step.function = gCenterSteps[108] /* LeaveShelf */.function;
  step.adjust = gCenterSteps[108].adjust - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->root.flags = (unsigned char) (scene->root.flags | SCENE_CONTROL_LOCKED);
}
