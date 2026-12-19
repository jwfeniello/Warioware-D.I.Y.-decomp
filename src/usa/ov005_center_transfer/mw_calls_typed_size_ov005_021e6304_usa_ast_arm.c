/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartReturnToBoxChoice ov005_021e6304_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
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
