/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowThemeFlagNumbers ov005_021f473c_usa_m2c_sweep_sp2p4_byte_s
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center.h"
void SetControlVisibility();

/* Shows or hides the digits on the theme flags. */
void ShowThemeFlagNumbers(CenterScene *scene, int show) {
    int theme;
    int digit;

    theme = 0;
    do {
        digit = 0;
next:
        SetControlVisibility((digit * sizeof(MenuSprite)) +
                                 ((theme * (2 * sizeof(MenuSprite))) + (void *)scene->storeDigits), show);
        digit += 1;
        if (digit < 2) {
            goto next;
        }
        theme += 1;
    } while (theme < CENTER_THEMES);
}
