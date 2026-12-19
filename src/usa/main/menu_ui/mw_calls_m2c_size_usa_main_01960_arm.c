/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMaskWindow main_02046830_usa_m2c
#define SaveMaskDisplay target_02046980
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SaveMaskDisplay();

/* The window registers the rows are sent to each frame. */
#define REG_WIN0H 0x04000040
#define REG_WIN1H 0x04000042
#define REG_SUB_WIN0H 0x04001040
#define REG_SUB_WIN1H 0x04001042
#define MASK_WINDOW_0 2            /* MaskBits.window0 */

/* Chooses the screen (GRAPHICS_MAIN_ENGINE or _SUB_ENGINE) and the display
 * window (MASK_WINDOW_0_BIT or MASK_WINDOW_1_BIT) the mask works with, and
 * keeps that screen's settings (SaveMaskDisplay). With another window
 * number the mask has no register to send its rows to. */
void SelectMaskWindow(MenuMask *mask, int engine, int window) {
    mask->rowTarget = 0;
    if (engine & GRAPHICS_MAIN_ENGINE) {
        mask->bits = (unsigned char)((mask->bits & ~1) | 1); /* MaskBits.mainScreen */
        if (window & MASK_WINDOW_0_BIT) {
            mask->bits = (unsigned char)(mask->bits | MASK_WINDOW_0);
            mask->rowTarget = (void *)REG_WIN0H;
        } else if (window & MASK_WINDOW_1_BIT) {
            mask->bits = (unsigned char)(mask->bits & ~MASK_WINDOW_0);
            mask->rowTarget = (void *)REG_WIN1H;
        }
    } else if (engine & GRAPHICS_SUB_ENGINE) {
        mask->bits = (unsigned char)(mask->bits & ~1);
        if (window & MASK_WINDOW_0_BIT) {
            mask->bits = (unsigned char)(mask->bits | MASK_WINDOW_0);
            mask->rowTarget = (void *)REG_SUB_WIN0H;
        } else if (window & MASK_WINDOW_1_BIT) {
            mask->bits = (unsigned char)(mask->bits & ~MASK_WINDOW_0);
            mask->rowTarget = (void *)REG_SUB_WIN1H;
        }
    }
    SaveMaskDisplay();
}
