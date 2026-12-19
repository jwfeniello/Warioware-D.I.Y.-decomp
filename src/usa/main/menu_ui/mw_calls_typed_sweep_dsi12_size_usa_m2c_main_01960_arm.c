/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveMaskDisplay main_02046980_usa_m2c_sweep_dsi12_volatile_s
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* The display settings and the mask are read and written as volatile, in the
 * order the retail code has. */
#define SCREENS ((volatile MenuDisplayWindows *)gScreens)

/* Keeps the display settings of the mask's screen that it changes while it
 * moves; RestoreMaskDisplay puts them back. */
void SaveMaskDisplay(volatile MenuMask *mask) {
    unsigned char effectOn;
    unsigned char mainLayers;
    unsigned char subLayers;

    if (((volatile MaskBits *)&mask->bits)->mainScreen != 0) {
        mask->savedBlend[0] = SCREENS->mainEffect[0];
        mask->savedBlend[1] = SCREENS->mainEffect[1];
        mask->savedBlend[2] = SCREENS->mainEffect[2];
        mask->savedBlend[3] = SCREENS->mainBrightness;
        mask->savedWindows = SCREENS->mainWindowEnable;
        if (((volatile MaskBits *)&mask->bits)->window0 != 0) {
            mainLayers = SCREENS->mainWindow0Layers;
        } else {
            mainLayers = SCREENS->mainWindow1Layers;
        }
        mask->savedWindowLayers = mainLayers;
        effectOn = SCREENS->mainEffectOn;
    } else {
        mask->savedBlend[0] = SCREENS->subEffect[0];
        mask->savedBlend[1] = SCREENS->subEffect[1];
        mask->savedBlend[2] = SCREENS->subEffect[2];
        mask->savedBlend[3] = SCREENS->subBrightness;
        mask->savedWindows = SCREENS->subWindowEnable;
        if (((volatile MaskBits *)&mask->bits)->window0 != 0) {
            subLayers = SCREENS->subWindow0Layers;
        } else {
            subLayers = SCREENS->subWindow1Layers;
        }
        mask->savedWindowLayers = subLayers;
        effectOn = SCREENS->subEffectOn;
    }
    mask->savedEffect = effectOn;
}
