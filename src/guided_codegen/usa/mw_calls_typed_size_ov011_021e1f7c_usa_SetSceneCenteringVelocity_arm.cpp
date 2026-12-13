/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AimLoneTargetAtCenter ov011_021e1f7c_usa_SetSceneCenteringVelocity
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* When the lone target i is freed: sets the lone velocity so that it
 * reaches the centre (STAFF_CENTER_X, STAFF_CENTER_Y) in STAFF_LONE_EASE
 * frames; ProcessSceneDataTable moves it there. */
extern "C" void AimLoneTargetAtCenter(StaffRoll *scene, int i) {
  StaffRoll *at = STAFF_ELEMENT(scene, targets, i);
  int x = at->targets[0].x - STAFF_CENTER_X;
  int y = at->targets[0].y - STAFF_CENTER_Y;
  scene->lone.vx = -STAFF_FX(x) / STAFF_LONE_EASE;
  scene->lone.vy = -STAFF_FX(y) / STAFF_LONE_EASE;
}
