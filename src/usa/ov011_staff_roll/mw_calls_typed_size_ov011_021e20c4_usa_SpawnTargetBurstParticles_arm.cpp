/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SpawnTargetBurstParticles ov011_021e20c4_usa_SpawnTargetBurstParticles
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021e0318 target_021e0318
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
extern unsigned char gRandom[];
int RandomRangeInclusive_01ff80b4(unsigned char *, int, int);
void SetSpriteAnimationIndex(unsigned char *, short), SetSpritePosition_021e0318(MenuSprite *, short, short),
    SetControlVisibility(MenuSprite *, int);
}

/* Particle i, addressed from the scene as the retail code does. */
#define PARTICLE (STAFF_ELEMENT(scene, particles, i)->particles[0])
/* The largest particle speed, 4 pixels a frame (20.12). */
#define BURST_SPEED STAFF_FX(4)

/* Bursts a freed creature of `kind` at (x, y) into gStaffBurstCounts[kind]
 * particles, taking free slots: in turn up-left, up-right, down-right,
 * down-left, then two slow ones in any direction, each with a random
 * animation. */
extern "C" void SpawnTargetBurstParticles(StaffRoll *scene, short x, short y, int kind) {
  int count = gStaffBurstCounts[kind];
  int made = 0;
  for (int i = 0; i < STAFF_PARTICLES; ++i) {
    StaffParticle *particle = &PARTICLE;
    if (PARTICLE.active)
      continue;
    particle->active = 1;
    PARTICLE.frames = 0;
    PARTICLE.x = x << 12;
    PARTICLE.y = y << 12;
    switch (made % 6) {
    case 0:
      PARTICLE.dx = RandomRangeInclusive_01ff80b4(gRandom, -BURST_SPEED, 0);
      PARTICLE.dy = RandomRangeInclusive_01ff80b4(gRandom, -BURST_SPEED, 0);
      break;
    case 1:
      PARTICLE.dx = RandomRangeInclusive_01ff80b4(gRandom, 0, BURST_SPEED);
      PARTICLE.dy = RandomRangeInclusive_01ff80b4(gRandom, -BURST_SPEED, 0);
      break;
    case 2:
      PARTICLE.dx = RandomRangeInclusive_01ff80b4(gRandom, 0, BURST_SPEED);
      PARTICLE.dy = RandomRangeInclusive_01ff80b4(gRandom, 0, BURST_SPEED);
      break;
    case 3:
      PARTICLE.dx = RandomRangeInclusive_01ff80b4(gRandom, -BURST_SPEED, 0);
      PARTICLE.dy = RandomRangeInclusive_01ff80b4(gRandom, 0, BURST_SPEED);
      break;
    case 4:
    default:
      PARTICLE.dx = RandomRangeInclusive_01ff80b4(gRandom, -STAFF_FX_ONE, STAFF_FX_ONE);
      PARTICLE.dy = RandomRangeInclusive_01ff80b4(gRandom, -STAFF_FX_ONE, STAFF_FX_ONE);
      break;
    }
    short animation = RandomRangeInclusive_01ff80b4(gRandom, 0, 2) + STAFF_ANIM_PARTICLE;
    /* burstSprites[i], indexed from the sparks as the retail code does */
    MenuSprite *sprite = &STAFF_SPRITES(scene->sparks)[i + STAFF_SPARKS];
    SetSpriteAnimationIndex(sprite->image, animation);
    SetSpritePosition_021e0318(sprite, x, y);
    SetControlVisibility(sprite, 1);
    ++made;
    if (!--count)
      break;
  }
}
