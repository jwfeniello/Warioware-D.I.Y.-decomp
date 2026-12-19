/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiShelfFade ov005_021e97f4_usa_ast
#define SetCenterStep target_021fc004_a2268080218
#define CanRunStep target_021fc1d8
#define IsScreenDark target_022028b8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kReturnToWiiMenuStep gCenterSteps[168]  /* 021e987c */

/* Waits until the touch screen is dark, then every frame
 * ReturnToWiiMenuStep. */
void WaitForWiiShelfFade(CenterScene *scene)
{
  SceneCallback step;
  if ((CanRunStep(scene) != 0) && (IsScreenDark(scene) != 0))
  {
    SetCenterStep(scene, 0, gNoCallback);
    step.words[0] = kReturnToWiiMenuStep.words[0];
    step.words[1] = kReturnToWiiMenuStep.words[1] - SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->root.flags |= SCENE_CONTROL_LOCKED;
  }
}
