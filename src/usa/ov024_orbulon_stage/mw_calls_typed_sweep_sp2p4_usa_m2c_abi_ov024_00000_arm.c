/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetOrbulonHeight ov024_021eef68_usa_m2c_abi_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int SetSpriteAnimationIndex();
int SetControlVisibility();
int _s32_div_f();
/* The same division, declared to return both its results: the remainder is
 * in the high word. */
extern unsigned long long target_020b3f68_pair();
#define LAST_DIGIT(value) ((unsigned int)(target_020b3f68_pair(value, 10) >> 32))

/* The height on the top screen, up to three digits without leading
 * zeros. */
void SetOrbulonHeight(OrbulonStage *stage, int score) {
    SetSpriteAnimationIndex(stage->heightDigits[0].image,
                            (short)(LAST_DIGIT(_s32_div_f(score, 100)) + ORBULON_SUB_DIGIT_0));
    SetSpriteAnimationIndex(stage->heightDigits[1].image,
                            (short)(LAST_DIGIT(_s32_div_f(score, 10)) + ORBULON_SUB_DIGIT_0));
    SetSpriteAnimationIndex(stage->heightDigits[2].image,
                            (short)(LAST_DIGIT(score) + ORBULON_SUB_DIGIT_0));
    if (score < 100)
        SetControlVisibility(&stage->heightDigits[0], 0);
    else
        SetControlVisibility(&stage->heightDigits[0], 1);
    if (score < 10)
        SetControlVisibility(&stage->heightDigits[1], 0);
    else
        SetControlVisibility(&stage->heightDigits[1], 1);
    SetControlVisibility(&stage->heightDigits[2], 1);
}
