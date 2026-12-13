/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnStaffPenTrail ov011_021e19d8_usa_SpawnSceneMotionSprite
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(unsigned char *, int);
}

/* Shows the next pen trail sprite (STAFF_TRAILS, used in turn) at (x, y),
 * where the touch pen is. */
extern "C" void SpawnStaffPenTrail(StaffRoll *scene, short x, short y) {
  MenuSprite *trail = &scene->trailSprites[scene->nextTrail];
  trail->x = x;
  trail->y = y;
  SetControlVisibility(&scene->trailSprites[scene->nextTrail], 1);
  SetSpriteAnimationIndex(STAFF_SPRITES(scene->trailSprites)[scene->nextTrail].image, STAFF_ANIM_TRAIL);
  if (++scene->nextTrail >= STAFF_TRAILS)
    scene->nextTrail = 0;
}
