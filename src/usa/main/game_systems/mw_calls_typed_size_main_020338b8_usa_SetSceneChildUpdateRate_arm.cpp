/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMicrogameDisplayTempo main_020338b8_usa_SetSceneChildUpdateRate
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define GetDisplayChild target_0201168c
#define __dynamic_cast target_020b6384
/* NAMES END */
#include "wwdiy/microgame_engine.h"

// The widget list's entry count (+0xcc) and a particle widget's step per
// frame (+0x30, 20.12).
#define LIST_COUNT 0xcc
#define PARTICLE_STEP 0x30
extern "C" {
// RTTI of the list entry type and of the particle widget type.
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
u8 *GetDisplayChild(u8 *, unsigned),
    *__dynamic_cast(u8 *, const void *, const void *, int);
}

// Display slot 7: gives every particle widget a step of
// tempo * 0x1000 / 120 per frame, so they move at the game's speed.
extern "C" void SetMicrogameDisplayTempo(MicrogameDisplay *display, int tempo) {
  int i = 0;
  int step = (tempo << MICROGAME_FIXED_SHIFT) / MICROGAME_TEMPO_BASE;
  for (; i < *(unsigned *)(display->particles + LIST_COUNT); i++) {
    u8 *particle = GetDisplayChild(display->particles, i);
    if (particle)
      particle = __dynamic_cast(particle, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    *(int *)(particle + PARTICLE_STEP) = step;
  }
}
