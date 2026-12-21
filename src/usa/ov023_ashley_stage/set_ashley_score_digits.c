#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

int SetSpriteAnimationIndex();
int _s32_div_f();
/* The same division, declared to return both its results: the remainder is
 * in the high word. */
extern unsigned long long target_020b3f68_pair();
#define LAST_DIGIT(value) ((unsigned int)(target_020b3f68_pair(value, 10) >> 32))

/* The score on the top screen, three digits. */
void SetAshleyScoreDigits(AshleyStage *stage, int score) {
    SetSpriteAnimationIndex(stage->scoreDigits[0].image,
                            (short)(LAST_DIGIT(_s32_div_f(score, 100)) + ASHLEY_SUB_DIGIT_0));
    SetSpriteAnimationIndex(stage->scoreDigits[1].image,
                            (short)(LAST_DIGIT(_s32_div_f(score, 10)) + ASHLEY_SUB_DIGIT_0));
    SetSpriteAnimationIndex(stage->scoreDigits[2].image,
                            (short)(LAST_DIGIT(score) + ASHLEY_SUB_DIGIT_0));
}
