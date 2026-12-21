#include "wwdiy/center_exchange.h"
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
}

/* Sets the scene's step, the function run every frame (base.control.step), or
 * clears it when `on` is 0. There is one at a time. */
extern "C" void SetCenterStep(CenterScene *scene, int on, Callback step) {
  if (!on)
    step = gNoCallback;
  *(Callback *)&scene->base.control.step = step;
  scene->stepSet = step != 0;
}
