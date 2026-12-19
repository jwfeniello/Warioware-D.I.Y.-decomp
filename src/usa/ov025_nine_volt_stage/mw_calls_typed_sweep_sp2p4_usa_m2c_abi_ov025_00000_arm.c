/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNineVoltScore ov025_021ef538_usa_m2c_abi_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/nine_volt_stage.h"

typedef unsigned long long u64;
/* The division routine returns the quotient and, in the second register, the
 * remainder. */
#define REMAINDER(value) ((unsigned int)((u64)(value) >> 32))

int SetSpriteAnimationIndex();
extern u64 target_020b3f68_pair();
unsigned short _s32_div_f();

/* Shows a score (0-999) with the three red digits, leading zeros included. */
void ShowNineVoltScore(NineVoltStage *stage, unsigned short score) {
    SetSpriteAnimationIndex(stage->scoreDigits[0].image,
                            (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(score, 100), 10)) + NINE_VOLT_SUB_DIGIT));
    SetSpriteAnimationIndex(stage->scoreDigits[1].image,
                            (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(score, 10), 10)) + NINE_VOLT_SUB_DIGIT));
    SetSpriteAnimationIndex(stage->scoreDigits[2].image,
                            (short)(REMAINDER(target_020b3f68_pair(score, 10)) + NINE_VOLT_SUB_DIGIT));
}
