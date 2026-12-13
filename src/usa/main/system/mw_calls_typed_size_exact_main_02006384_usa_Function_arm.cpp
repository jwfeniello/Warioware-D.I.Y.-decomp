/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StreamEffectWave main_02006384_usa_Function
#define RuntimeU32Div target_020b4174
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/system.h"
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
u32 RuntimeU32Div(u32 num, u32 den);
s32 _s32_div_f(s32 num, s32 den);
}

/* Stream effect 1 (SOUND_EFFECT_WAVE; the name StreamEffectWave is
 * wrong), called for each block of the left and right channels (`count`
 * bytes, count / 2 samples each): the gain rises and falls linearly between level/127 * 0.5 and
 * 1.0 over two periods of callbacks (15, or *rate ms at 60 a second). Does
 * nothing when `skip` is set or there is no state. */
extern "C" void StreamEffectWave(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    SoundEffectState *state;
    u32 i;
    u32 denom;
    u32 base;
    s32 rest;
    s32 mix;
    u32 period;
    u32 *rate;
    u32 pos;

    if (skip != 0)
        return;
    state = (SoundEffectState *)arg;
    if (state == 0)
        return;
    period = SOUND_EFFECT_PERIOD;
    rate = state->rate;
    if (rate != 0 && *rate != 0)
        period = RuntimeU32Div(*rate * 60, 1000) + 1;
    state->counter = state->counter + 1;
    if (state->counter >= period * 2)
        state->counter = 0;
    pos = state->counter;
    if (pos >= period)
        pos = period * 2 - pos;
    mix = _s32_div_f(state->level << 11, 0x7f);
    rest = FX_ONE - mix;
    base = pos * (count >> 1);
    denom = period * (count >> 1);
    for (i = 0; i < (count >> 1); i++) {
        s32 t = (s32)(base + i);
        s32 m;
        if (t < 0)
            t = 0;
        m = mix + RuntimeU32Div(rest * t, denom);
        left[i] = (s16)((m * left[i]) / 4096);
        right[i] = (s16)((m * right[i]) / 4096);
    }
}
