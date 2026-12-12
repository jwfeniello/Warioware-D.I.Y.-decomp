/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeFixedPointMath main_02006384_usa_Function
#define RuntimeU32Div target_020b4174
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

extern "C" {
u32 RuntimeU32Div(u32 num, u32 den);
s32 _s32_div_f(s32 num, s32 den);
}

#define F32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define F8(p, off) (*(u8 *)((u8 *)(p) + (off)))

extern "C" void ComputeFixedPointMath(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    u8 *state;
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
    state = (u8 *)arg;
    if (state == 0)
        return;
    period = 15;
    rate = *(u32 **)(state + 0xc);
    if (rate != 0 && *rate != 0)
        period = RuntimeU32Div(*rate * 60, 1000) + 1;
    F32(state, 0) = F32(state, 0) + 1;
    if (F32(state, 0) >= period * 2)
        F32(state, 0) = 0;
    pos = F32(state, 0);
    if (pos >= period)
        pos = period * 2 - pos;
    mix = _s32_div_f(F8(state, 4) << 11, 0x7f);
    rest = 0x1000 - mix;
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
