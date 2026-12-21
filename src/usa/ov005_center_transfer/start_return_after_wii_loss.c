#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kReturnAfterWiiLoss gCenterSteps[415]  /* 021e9720 */

/* Dark after a lost connection while shipping: takes the delivery off the
 * top screen, then every frame ReturnAfterWiiLoss. */
void StartReturnAfterWiiLoss(CenterScene *scene)
{
  SceneCallback step;
  CloseDelivery(scene);
  step.words[0] = kReturnAfterWiiLoss.words[0];
  step.words[1] = kReturnAfterWiiLoss.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  scene->root.flags |= SCENE_CONTROL_LOCKED;
}
