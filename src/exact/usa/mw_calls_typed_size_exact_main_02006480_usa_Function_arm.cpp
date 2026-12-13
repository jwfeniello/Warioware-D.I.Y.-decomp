/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StreamEffectPulse main_02006480_usa_Function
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

/* Stream effect 2 (SOUND_EFFECT_PULSE), called for each block of the left
 * and right channels (`count` bytes, count / 2 samples each): full gain
 * for one period of callbacks (15, or *rate ms at 60 a second), then
 * level/127 * 0.5 for the next, with 128-sample ramps at the ends of the
 * periods. Does nothing when `skip` is set or there is no state. */
extern "C" void StreamEffectPulse(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    SoundEffectState *state;
    u32 period;
    u32 *rate;
    u32 pos;
    s32 mix;
    s32 gain;
    int atEnd;
    int atMid;
    u32 half;
    u32 start;
    int i;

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
    mix = _s32_div_f(state->level << 11, 0x7f);
    atEnd = (pos == period * 2 - 1);
    atMid = (pos == period - 1);
    gain = (pos < period) ? FX_ONE : mix;
    count >>= 1;
    start = count - 0x80;
    for (i = 0; i < count; i++) {
        if ((atEnd || atMid) && i > start) {
            u32 k = i - start;
            if (atMid)
                k = 0x80 - k;
            gain = mix + ((u32)((FX_ONE - mix) * k) >> 7);
        }
        left[i] = (s16)((gain * left[i]) / 4096);
        right[i] = (s16)((gain * right[i]) / 4096);
    }
}
