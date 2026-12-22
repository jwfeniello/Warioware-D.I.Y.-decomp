#include "wwdiy/staff_roll.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
typedef unsigned int u32;
typedef unsigned long long u64;

/* _s32_div_f (0x020b3f68) returns the quotient in r0 and the remainder in
 * r1. target_020b3f68_pair is the same routine declared as returning
 * both, so that REMAINDER can read r1; a plain `%` compiles to an inline
 * multiply instead of the call. */
#define REMAINDER(pair) ((u32)((u64)(pair) >> 32))
extern u64 target_020b3f68_pair(int, int);
void SetSpriteAnimationIndex(void *, short);

/* Shows the score on the three digit sprites: hundreds, tens, ones. */
void ShowStaffScore(StaffRoll *scene) {
    SetSpriteAnimationIndex(scene->digits[0].image, (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(scene->score, 100), 10)) + STAFF_ANIM_DIGIT));
    SetSpriteAnimationIndex(scene->digits[1].image, (short)(REMAINDER(target_020b3f68_pair(_s32_div_f(scene->score, 10), 10)) + STAFF_ANIM_DIGIT));
    SetSpriteAnimationIndex(scene->digits[2].image, (short)(REMAINDER(target_020b3f68_pair(scene->score, 10)) + STAFF_ANIM_DIGIT));
}
