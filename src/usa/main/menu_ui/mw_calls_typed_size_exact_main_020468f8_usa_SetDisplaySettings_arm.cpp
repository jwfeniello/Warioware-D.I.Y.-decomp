/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMaskBrightness main_020468f8_usa_SetDisplaySettings
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Values SetMaskBrightness writes to the effect words (mainEffect[3]):
 * probably the effect mode and the two plane masks (0x3D: every layer
 * but BG1). */
#define MASK_EFFECT_MODE 2
#define MASK_EFFECT_PLANES 61

/* Sets the colour effect of the mask's screen to `brightness` (0 to -8
 * while a mask opens) and clears the layer byte of the mask's window. */
extern "C" void SetMaskBrightness(MenuMask *mask, int brightness) {
  MenuDisplayWindows *g = &gMenuDisplayWindows;
  if (MASK_BITS(mask)->mainScreen) {
    g->mainEffect[0] = MASK_EFFECT_MODE;
    g->mainEffect[1] = MASK_EFFECT_PLANES;
    g->mainEffect[2] = MASK_EFFECT_PLANES;
    g->mainBrightness = brightness;
    if (MASK_BITS(mask)->window0)
      g->mainWindow0Layers = 0;
    else
      g->mainWindow1Layers = 0;
    g->mainEffectOn = 1;
  } else {
    g->subEffect[0] = MASK_EFFECT_MODE;
    g->subEffect[1] = MASK_EFFECT_PLANES;
    g->subEffect[2] = MASK_EFFECT_PLANES;
    g->subBrightness = brightness;
    if (MASK_BITS(mask)->window0)
      g->subWindow0Layers = 0;
    else
      g->subWindow1Layers = 0;
    g->subEffectOn = 1;
  }
}
