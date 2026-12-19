/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartReturnAfterLoss ov005_021e6340_usa_ast
#define SetCenterStep target_021fc004_a2268080218
#define CloseDelivery target_021fb6cc
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kReturnAfterLossStep gCenterSteps2[7]  /* 021e6294 */

/* The screen is dark after a lost connection: takes the delivery off the
 * top screen, then every frame ReturnAfterLossStep. */
void StartReturnAfterLoss(CenterScene *scene)
{
  SceneCallback step;
  CloseDelivery(scene);
  step.words[0] = kReturnAfterLossStep.words[0];
  step.words[1] = kReturnAfterLossStep.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
