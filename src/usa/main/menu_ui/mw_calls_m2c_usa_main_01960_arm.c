/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_02046814 main_02046814_usa_m2c
#define StartMaskTransition main_020463c0_usa_m2c
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SetControlVisibility();
int _s32_div_f();

/* Limits *value to minimum..maximum. */
void ClampInt_02046814(int *value, int minimum, int maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
}

#define MASK_SCALE_AUTO (-1)
#define MASK_MAX_SCALE 8

/* Starts opening or closing the mask over `duration` frames: it shrinks
 * from, or grows to, `scale` times its size. MASK_SCALE_AUTO picks the
 * scale that covers the whole screen, at most 8. */
void StartMaskTransition(MenuMask *mask, signed char mode, short duration, short scale) {
    int scaleY;
    int covering;

    mask->mode = mode;
    mask->duration = duration;
    if (scale == MASK_SCALE_AUTO) {
        covering = _s32_div_f(MASK_SCREEN_WIDTH / 2, mask->halfWidth) + 1;
        scaleY = _s32_div_f(MASK_ROWS / 2, mask->halfHeight) + 1;
        if (covering < scaleY) {
            covering = scaleY;
        }
        mask->scale = (short)covering;
        if (mask->scale < 1) {
            mask->scale = 1;
        }
        if (mask->scale > MASK_MAX_SCALE) {
            mask->scale = MASK_MAX_SCALE;
        }
    } else {
        mask->scale = scale;
    }
    SetControlVisibility(mask, 1U);
    mask->timer = 0;
    mask->flags21 = (unsigned char)((mask->flags21 & ~1) | 1);
    mask->buffer = 0;
}
