/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MixStereoSamples main_02006688_usa_Function
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
u32 RuntimeU32Div(u32 num, u32 den);
s32 _s32_div_f(s32 num, s32 den);
}

struct State {
    u32 counter;
    u8 level;
    s16 *hist;
    u32 *rate;
};

#define CLAMP16(v) ((v) > 0x7fff ? 0x7fff : ((v) < -0x8000 ? -0x8000 : (v)))

extern "C" void MixStereoSamples(s16 *left, s16 *right, u32 count, int skip, void *arg)
{
    u32 level;
    s32 drive;
    s32 volume;
    s32 feedback;
    u32 off;
    u32 *rate;
    s16 *hist;
    u32 i;

    State *state;
    if (skip != 0)
        return;
    state = (State *)arg;
    if (state == 0 || state->hist == 0)
        return;
    state->counter++;
    if (state->counter >= 15)
        state->counter = 0;
    level = state->level;
    drive = _s32_div_f((level * 3) << 14, 0x7f) + 0x8000;
    volume = _s32_div_f((0x7f - level) * 0x19a, 0x7f) + 0x99 + 0x100;
    off = (count * state->counter) >> 1;
    rate = state->rate;
    if (rate != 0 && *rate != 0)
        volume = RuntimeU32Div(*rate << 12, 0xfa);
    hist = state->hist;
    feedback = _s32_div_f(drive, 0x50);

    for (i = 0; i < (count >> 1); i++) {
        s32 r;
        s32 l = (drive * left[i]) / 4096;
        r = (drive * right[i]) / 4096;
        if (l > 0x7fff) l = 0x7fff; else if (l < -0x8000) l = -0x8000;
        if (r > 0x7fff) r = 0x7fff; else if (r < -0x8000) r = -0x8000;
        left[i] = (s16)((volume * (l + (feedback * hist[off + i]) / 4096)) / 4096);
        right[i] = (s16)((volume * (r + (feedback * hist[off + i]) / 4096)) / 4096);
    }
}
