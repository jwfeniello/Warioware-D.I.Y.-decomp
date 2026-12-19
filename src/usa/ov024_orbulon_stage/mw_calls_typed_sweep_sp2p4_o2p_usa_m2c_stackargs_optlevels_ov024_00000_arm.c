/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowOrbulonHeight ov024_021ef05c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/orbulon_stage.h"

/* Shows the height again, without its leading zeros; which digits are zero
 * is read from the pictures they show. */
void ShowOrbulonHeight(OrbulonStage *stage) {
    int i;

    SetControlVisibility(&stage->heightDigits[2], 1);
    if (SPRITE_ANIMATION(&stage->heightDigits[0]) == ORBULON_SUB_DIGIT_0) {
        SetControlVisibility(&stage->heightDigits[0], 0);
        if (SPRITE_ANIMATION(&stage->heightDigits[1]) == ORBULON_SUB_DIGIT_0) {
            SetControlVisibility(&stage->heightDigits[1], 0);
            return;
        }
        SetControlVisibility(&stage->heightDigits[1], 1);
        return;
    }
    i = 0;
    do {
        SetControlVisibility(&stage->heightDigits[i], 1);
        i += 1;
    } while (i < STAGE_SCORE_DIGITS);
}
