/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStaffExplosions ov011_021e18fc_usa_UpdateSceneMotionEvents
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SpawnStaffSpark target_021e17ac
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
extern unsigned char gRandom[];
void SpawnStaffSpark(StaffRoll *, short, short, int);
int RandomRangeInclusive_01ff80b4(unsigned char *, int, int);
}

/* Runs the explosions: every STAFF_EXPLOSION_PERIOD frames an active one
 * makes a spark within 24 x 16 pixels of its place, and it ends after
 * STAFF_EXPLOSION_FRAMES. The element pointer taken first is used only
 * to clear `active`; the other accesses index the scene's array, as the
 * retail register use needs. */
extern "C" void UpdateStaffExplosions(StaffRoll *scene) {
  short x;
  for (int i = 0; i < STAFF_EXPLOSIONS; i++) {
    StaffExplosion *explosion;
    explosion = &STAFF_ELEMENT(scene, explosions, i)->explosions[0];
    if (!scene->explosions[i].active)
      continue;
    if (scene->explosions[i].frames % STAFF_EXPLOSION_PERIOD == 0) {
      x = scene->explosions[i].x + RandomRangeInclusive_01ff80b4(gRandom, -24, 24);
      short y = scene->explosions[i].y + RandomRangeInclusive_01ff80b4(gRandom, -16, 16);
      SpawnStaffSpark(scene, x, y, 1);
    }
    if (++scene->explosions[i].frames > STAFF_EXPLOSION_FRAMES)
      explosion->active = 0;
  }
}
