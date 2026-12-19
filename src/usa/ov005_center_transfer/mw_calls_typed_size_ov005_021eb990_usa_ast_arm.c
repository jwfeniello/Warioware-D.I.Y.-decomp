/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCrateOwnerPageStep ov005_021eb990_usa_ast
#define SetCenterStep target_021fc004_a2268080218
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kUpdateCrateOwnerPage gCenterSteps[352]  /* 021eb9e0 */

/* First step of the Warehouse's menu: once the page stands, every frame
 * UpdateCrateOwnerPage. */
void StartCrateOwnerPageStep(CenterScene *scene)
{
  SceneCallback step;
  if (CanRunStep(scene) != 0)
  {
    step.words[0] = kUpdateCrateOwnerPage.words[0];
    step.words[1] = kUpdateCrateOwnerPage.words[1] - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
  }
}
