#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kReturnToBoxChoiceStep gCenterSteps[221]  /* 021e6284 */

/* The shelf has faded out after "Back": every frame from now on
 * ReturnToBoxChoiceStep. */
void StartReturnToBoxChoice(CenterScene *scene)
{
  SceneCallback step;
  step.words[0] = kReturnToBoxChoiceStep.words[0];
  step.words[1] = kReturnToBoxChoiceStep.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
