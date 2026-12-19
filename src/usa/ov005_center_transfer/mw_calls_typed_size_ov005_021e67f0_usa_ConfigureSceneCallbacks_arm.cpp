/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FadeFromShelf ov005_021e67f0_usa_ConfigureSceneCallbacks
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
#define gNoCallback target_020bfc00
#define ShowCase target_02201e48
/* NAMES END */
#include "wwdiy/center_calls.h"

/* Closes the case and fades the shelf out (the top screen too while a
 * delivery is on it), then runs `done`. */
extern "C" void FadeFromShelf(CenterScene *scene, SceneCallback done) {
  StartCenterFadeOut(scene, done, 0, scene->deliveryShown, 1);
  SetCenterStep(scene, 0, gNoCallback);
  ShowCase(scene, 0, 0, 0);
}
