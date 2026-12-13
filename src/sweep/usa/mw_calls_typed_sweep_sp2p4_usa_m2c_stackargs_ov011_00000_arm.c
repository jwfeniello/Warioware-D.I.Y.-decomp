/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowStaffScore ov011_021e16f4_usa_m2c_stackargs_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "wwdiy/staff_roll.h"
typedef unsigned int u32;
typedef unsigned long long u64;

/* _s32_div_f (0x020b3f68) returns the quotient in r0 and the remainder in
 * r1. target_020b3f68_pair is the same routine declared as returning
 * both, so that REMAINDER can read r1; a plain `%` compiles to an inline
 * multiply instead of the call. */
#define REMAINDER(pair) ((u32)((u64)(pair) >> 32))
extern u64 target_020b3f68_pair(int, int);
int _s32_div_f(int, int);
void SetSpriteAnimationIndex(void *, short);

/* Shows the score on the three digit sprites: hundreds, tens, ones. */
void ShowStaffScore(StaffRoll *scene) {
    SetSpriteAnimationIndex(scene->digits[0].image, (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(scene->score, 100), 10)) + STAFF_ANIM_DIGIT));
    SetSpriteAnimationIndex(scene->digits[1].image, (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(scene->score, 10), 10)) + STAFF_ANIM_DIGIT));
    SetSpriteAnimationIndex(scene->digits[2].image, (short)(REMAINDER(target_020b3f68_pair(scene->score, 10)) + STAFF_ANIM_DIGIT));
}
