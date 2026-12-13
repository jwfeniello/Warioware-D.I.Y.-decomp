/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStaffBurstParticles ov011_021e22f8_usa_UpdateSceneParticles
#define SetControlVisibility target_0200ea20
#define SetSpritePosition_021e0318 target_021e0318
/* NAMES END */
#include "wwdiy/staff_roll.h"
extern "C" {
void SetSpritePosition_021e0318(MenuSprite *, short, short), SetControlVisibility(void *, int);
}

/* Particle i, addressed from the scene each time as the retail code does. */
#define PARTICLE (STAFF_ELEMENT(scene, particles, i)->particles[0])

/* Moves the active burst particles and their sprites; one ends after
 * STAFF_PARTICLE_FRAMES or when it is more than 8 pixels off the
 * 256 x 192 screen. The sprite is indexed from the start of the spark
 * array (burstSprites follow the sparks), which is how the retail code
 * addresses it. */
extern "C" void UpdateStaffBurstParticles(StaffRoll *scene) {
  for (int i = 0; i < STAFF_PARTICLES; i++) {
    unsigned char *active = &PARTICLE.active;
    if (!PARTICLE.active)
      continue;
    PARTICLE.x += PARTICLE.dx;
    PARTICLE.y += PARTICLE.dy;
    short x = PARTICLE.x >> 12;
    short y = PARTICLE.y >> 12;
    MenuSprite *sprite = &scene->sparks[i + STAFF_SPARKS]; /* burstSprites[i] */
    SetSpritePosition_021e0318(sprite, x, y);
    SetControlVisibility(sprite, 1);
    if (++PARTICLE.frames >= STAFF_PARTICLE_FRAMES || x < -8 || x > 256 + 8 ||
        y < -8 || y > 192 + 8) {
      *active = 0;
      SetControlVisibility(sprite, 0);
    }
  }
}
