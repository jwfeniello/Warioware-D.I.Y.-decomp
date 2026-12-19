/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_SetScoreDigits ov022_021eb0ec_usa_m2c_abi_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

/* The runtime's signed division returns the quotient in r0 and the
 * remainder in r1. Plain / and % link to another symbol than the rest of
 * the build expects, so the divisions are written as calls. */
int _s32_div_f();
extern u64 target_020b3f68_pair();
#define REMAINDER(value, divisor) ((unsigned int)(target_020b3f68_pair(value, divisor) >> 32))

void SetSpriteAnimationIndex();

/* Shows `score` (0-999) in the three digits on the top screen. */
void JimmyTStage_SetScoreDigits(JimmyTStage *stage, int score) {
    SetSpriteAnimationIndex(&stage->scoreDigits[0].image, (short)(REMAINDER(_s32_div_f(score, 100), 10) + JIMMY_SEQUENCE_DIGIT_0));
    SetSpriteAnimationIndex(&stage->scoreDigits[1].image, (short)(REMAINDER(_s32_div_f(score, 10), 10) + JIMMY_SEQUENCE_DIGIT_0));
    SetSpriteAnimationIndex(&stage->scoreDigits[2].image, (short)(REMAINDER(score, 10) + JIMMY_SEQUENCE_DIGIT_0));
}
