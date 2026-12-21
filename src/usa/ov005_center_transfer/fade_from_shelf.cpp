#include "wwdiy/center_calls.h"

/* Closes the case and fades the shelf out (the top screen too while a
 * delivery is on it), then runs `done`. */
extern "C" void FadeFromShelf(CenterScene *scene, SceneCallback done) {
  StartCenterFadeOut(scene, done, 0, scene->deliveryShown, 1);
  SetCenterStep(scene, 0, gNoCallback);
  ShowCase(scene, 0, 0, 0);
}
