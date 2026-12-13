/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitFallingSceneParticles ov011_021e23ec_usa_InitFallingSceneParticles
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

/* Scatters the falling sprites over the whole fall (x 8-248, y 8-504),
 * each with a random speed of 1-5 pixels a frame and one of two looks;
 * the faster ones get the first animation of the look's three. (Their
 * respawn, ResetFallingSceneParticle, picks the three the other way round.) */
extern "C" void InitFallingSceneParticles(StaffRoll *scene) {
  for (int i = 0; i < STAFF_FALLERS; i++) {
    int x = RandomRangeInclusive_01ff80b4(gRandom, STAFF_FX(8), STAFF_FX(248));
    int y = RandomRangeInclusive_01ff80b4(gRandom, STAFF_FX(8), STAFF_FX(STAFF_FALL_HEIGHT - 8));
    scene->fallers[i].x = x;
    scene->fallers[i].y = y;
    int speed = RandomRangeInclusive_01ff80b4(gRandom, STAFF_FX(1), STAFF_FX(5));
    scene->fallers[i].dx = 0;
    scene->fallers[i].dy = speed;
    int look = RandomRangeInclusive_01ff80b4(gRandom, 0, 1);
    if (speed > STAFF_FX(3))
      SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER);
    else if (speed > STAFF_FX(2))
      SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER + 1);
    else
      SetSpriteAnimationIndex(STAFF_SPRITES(scene->fallerSprites)[i].image, look * 3 + STAFF_ANIM_FALLER + 2);
  }
}
