/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWiiShelf ov005_021e887c_usa_ast
#define SetCenterStep target_021fc004_a2268080218
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kShowWiiShipShelfPage gCenterSteps2[8]  /* 021e88b8 */

/* Step after "Ship": every frame ShowWiiShipShelfPage, until the touch
 * screen is dark. */
void StartWiiShelf(CenterScene *scene)
{
  SceneCallback step;
  step.words[0] = kShowWiiShipShelfPage.words[0];
  step.words[1] = kShowWiiShipShelfPage.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
}
