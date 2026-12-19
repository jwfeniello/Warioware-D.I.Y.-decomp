/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShelfTabChange ov005_021e66b8_usa_ast
#define SetCenterStep target_021fc004_a2268080218
#define ShowCase target_02201e48
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
#define kLoadShelfTab gCenterSteps2[2]  /* 021e670c */

/* The touch screen is dark: LoadShelfTab every frame until it can load. */
void StartShelfTabChange(CenterScene *scene)
{
  SceneCallback step;
  step.words[0] = kLoadShelfTab.words[0];
  step.words[1] = kLoadShelfTab.words[1] - SCENE_CALLBACK_ADJUST;
  SetCenterStep(scene, 1, step);
  ShowCase(scene, 0, 0, 0);
}
