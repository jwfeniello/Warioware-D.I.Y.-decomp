/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetFallingSceneParticle ov011_021e25f4_usa_ResetFallingSceneParticle
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
extern unsigned char gRandom[];
int RandomRangeInclusive_01ff80b4(unsigned char *, int, int);
void SetSpriteAnimationIndex(unsigned char *, short);
}

/* Restarts falling sprite i above the top (y -8) at a random x with a
 * new random speed and look. The faster ones get the last animation of
 * the look's three, the reverse of InitFallingSceneParticles. */
extern "C" void ResetFallingSceneParticle(StaffRoll *scene, int i) {
  scene->fallers[i].x = RandomRangeInclusive_01ff80b4(gRandom, STAFF_FX(8), STAFF_FX(248));
  scene->fallers[i].y = STAFF_FX(-8);
  int speed = RandomRangeInclusive_01ff80b4(gRandom, STAFF_FX(1), STAFF_FX(5));
  scene->fallers[i].dx = 0;
  scene->fallers[i].dy = speed;
  int look = RandomRangeInclusive_01ff80b4(gRandom, 0, 1);
  if (speed > STAFF_FX(3))
    SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER + 2);
  else if (speed > STAFF_FX(2))
    SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER + 1);
  else
    SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER);
}
