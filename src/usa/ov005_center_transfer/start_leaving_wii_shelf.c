#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kWaitForWiiShelfFade gCenterSteps[413]  /* 021e97f4 */

/* Step after "Back" on the shipping shelf: every frame
 * WaitForWiiShelfFade. */
void StartLeavingWiiShelf(CenterScene *scene)
{
  SceneCallback step;
  step.words[0] = kWaitForWiiShelfFade.words[0];
  step.words[1] = kWaitForWiiShelfFade.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
