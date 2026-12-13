/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StreamEffectNoise main_020065ac_usa_Function
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 _s32_div_f(s32 num, s32 den);
}

/* Stream effect 3 (SOUND_EFFECT_NOISE; the name StreamEffectNoise is
 * probably wrong), called for each block of the left and right channels
 * (`count` bytes, count / 2 samples each): lowers the sound by
 * level/127 and adds 70% of that share of the noise file (samples), the
 * part for this callback of 15. Does nothing when `skip` is set or there is
 * no state or noise. */
extern "C" void StreamEffectNoise(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    s32 mix; s32 gain[2]; /* [0] = unity, [1] = dry gain */ SoundEffectState *state; s32 echo; u32 off; s16 *hist; u32 i;
    if (skip != 0)
        return;
    state = (SoundEffectState *)arg;
    if (state == 0 || state->samples == 0)
        return;
    state->counter = state->counter + 1;
    if (state->counter >= SOUND_EFFECT_PERIOD)
        state->counter = 0;
    mix = _s32_div_f(state->level << 12, 0x7f);
    off = (count * state->counter) >> 1;
    hist = state->samples;
    gain[1] = (gain[0] = FX_ONE) - mix;
    echo = _s32_div_f(mix * 0x46, 0x64);
    {
    for (i = 0; i < (count >> 1); i++) {
        left[i] = (s16)((gain[1] * left[i] + echo * (hist + off)[i]) / 4096);
        right[i] = (s16)((gain[1] * right[i] + echo * (hist + off)[i]) / 4096);
    }}
}
