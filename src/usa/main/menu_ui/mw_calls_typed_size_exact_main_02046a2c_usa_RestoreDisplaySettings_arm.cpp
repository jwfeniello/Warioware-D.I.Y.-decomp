/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreMaskDisplay main_02046a2c_usa_RestoreDisplaySettings
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Writes the display settings the mask saved back to its screen: the
 * effect words, the brightness, the window enable bits, its window's
 * layer byte and the effect switch. */
extern "C" void RestoreMaskDisplay(MenuMask *mask) {
  MenuDisplayWindows *t = &gMenuDisplayWindows;
  MaskBits *flags = MASK_BITS(mask);
  if (flags->mainScreen) {
    t->mainEffect[0] = mask->savedBlend[0];
    t->mainEffect[1] = mask->savedBlend[1];
    t->mainEffect[2] = mask->savedBlend[2];
    t->mainBrightness = mask->savedBlend[3];
    t->mainWindowEnable = mask->savedWindows;
    if (flags->window0)
      t->mainWindow0Layers = mask->savedWindowLayers;
    else
      t->mainWindow1Layers = mask->savedWindowLayers;
    t->mainEffectOn = mask->savedEffect;
  } else {
    t->subEffect[0] = mask->savedBlend[0];
    t->subEffect[1] = mask->savedBlend[1];
    t->subEffect[2] = mask->savedBlend[2];
    t->subBrightness = mask->savedBlend[3];
    t->subWindowEnable = mask->savedWindows;
    if (flags->window0)
      t->subWindow0Layers = mask->savedWindowLayers;
    else
      t->subWindow1Layers = mask->savedWindowLayers;
    t->subEffectOn = mask->savedEffect;
  }
}
