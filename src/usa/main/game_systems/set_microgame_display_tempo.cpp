#include "wwdiy/microgame_engine.h"
#include "wwdiy/decls/main_data.h"

// The widget list's entry count (+0xcc) and a particle widget's step per
// frame (+0x30, 20.12).
#define LIST_COUNT 0xcc
#define PARTICLE_STEP 0x30
extern "C" {
// RTTI of the list entry type and of the particle widget type.
extern u8 gTypeInfoCSprite[];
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
