/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionStaffTargetSprites ov011_021e13f0_usa_PositionSceneMotionSprites
#define SetStaffSpritePosition target_021e0318
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void SetStaffSpritePosition(MenuSprite *, short, short);
}

/* Places target i's sprites: the plate and the name at (x, y), and the
 * creature at its kind's offset above them while it is not freed (a freed
 * creature keeps its last place). */
extern "C" void PositionStaffTargetSprites(StaffRoll *scene, int i, int x, int y) {
  StaffTarget *target = &scene->targets[i];
  SetStaffSpritePosition(&scene->targetSprites[STAFF_PLATE(i)], x, y);
  SetStaffSpritePosition(&scene->targetSprites[STAFF_NAME(i)], x, y);
  int kind = target->kind;
  if (target->hitsLeft) {
    target->creatureX = x;
    target->creatureY = y + gStaffCreatureOffsets[kind];
  }
  SetStaffSpritePosition(&scene->targetSprites[STAFF_CREATURE(i)],
                             target->creatureX, target->creatureY);
}
