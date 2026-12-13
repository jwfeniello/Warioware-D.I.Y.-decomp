/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStaffExplosion ov011_021e18b0_usa_QueueSceneMotionEvent
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* Starts an explosion at (x, y) in the first free slot, if any; called
 * when a BIG or GUARDED creature is freed. UpdateSceneMotionEvents makes
 * its sparks. */
extern "C" void StartStaffExplosion(StaffRoll *scene, int x, int y) {
  for (int i = 0; i < STAFF_EXPLOSIONS; i++) {
    StaffRoll *at = STAFF_ELEMENT(scene, explosions, i);
    if (at->explosions[0].active)
      continue;
    at->explosions[0].active = 1;
    at->explosions[0].x = x;
    at->explosions[0].y = y;
    at->explosions[0].frames = 0;
    return;
  }
}
