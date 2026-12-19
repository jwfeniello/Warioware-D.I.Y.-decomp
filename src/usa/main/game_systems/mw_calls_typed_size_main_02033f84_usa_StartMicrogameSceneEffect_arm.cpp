/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicrogameSceneEffect main_02033f84_usa_StartMicrogameSceneEffect
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteResourceAt target_02007a24
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define GetDisplayChild target_0201168c
#define DynamicCast target_020b6384
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/microgame_play.h"
extern "C" {
// GetPaletteIndexForTarget turns VRAM target flags into a gPalettes index.
int GetPaletteIndexForTarget(int);
// (palette, byte offset, palette resource)
void LoadPaletteResourceAt(PaletteBuffer *, int, u8 *);
}
extern "C" {
// RTTI of the list entry type and of the particle widget type.
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[];
void SetControlVisibility(u8 *, int);
u8 *GetDisplayChild(u8 *, unsigned),
    *DynamicCast(u8 *, const void *, const void *, int);
}

// The widget list's entry count (+0xcc); a particle widget's step per
// frame (+0x30, 20.12) and flags (+0x20; bit 4 set while it moves).
#define LIST_COUNT 0xcc
#define PARTICLE_STEP 0x30
#define PARTICLE_FLAGS 0x20
#define PARTICLE_MOVING 16
#define PALETTE_ROW_BYTES 32

// Display slot 18 (effect), for an effect action (enum EffectMode):
// 0 starts the flash, 1 the shake (UpdateSceneFlashAndShake runs both), 2
// drops the confetti (the particles) at the tempo, 3 freezes: they stop
// and the main screen's BG and OBJ palette rows become the negative
// palette. Nothing happens once frozen.
extern "C" void
StartMicrogameSceneEffect(MicrogameDisplay *display, int effect, int tempo) {
  if (display->frozen)
    return;
  switch (effect) {
  case EFFECT_FLASH:
    display->flashTime = DISPLAY_FLASH_TIME;
    break;
  case EFFECT_SHAKE:
    display->shakeTime = DISPLAY_SHAKE_TIME;
    break;
  case EFFECT_CONFETTI:
    if (display->particles) {
      SetControlVisibility(display->particles, 1);
      int i = 0;
      int step = (tempo << MICROGAME_FIXED_SHIFT) / MICROGAME_TEMPO_BASE;
      for (; i < *(unsigned *)(display->particles + LIST_COUNT); i++) {
        u8 *particle = GetDisplayChild(display->particles, i);
        if (particle)
          particle =
              DynamicCast(particle, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
        *(int *)(particle + PARTICLE_STEP) = step;
        particle[PARTICLE_FLAGS] |= PARTICLE_MOVING;
      }
    }
    break;
  case EFFECT_FREEZE:
    display->frozen = 1;
    if (display->particles) {
      for (unsigned i = 0; i < *(unsigned *)(display->particles + LIST_COUNT);
           i++) {
        u8 *particle = GetDisplayChild(display->particles, i);
        if (particle)
          particle =
              DynamicCast(particle, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
        particle[PARTICLE_FLAGS] &= ~PARTICLE_MOVING;
      }
    }
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)],
                          display->bgPalette * PALETTE_ROW_BYTES, display->negativePalette);
    LoadPaletteResourceAt(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)],
                          display->objPalette * PALETTE_ROW_BYTES, display->negativePalette);
    break;
  }
}
