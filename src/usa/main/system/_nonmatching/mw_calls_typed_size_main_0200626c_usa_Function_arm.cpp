/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StreamEffectEcho main_0200626c_usa_Function
#define RuntimeU32Div target_020b4174
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

extern "C" {
u64 RuntimeU32Div(u32 num, u32 den);
s32 _s32_div_f(s32 num, s32 den);
}

#define UMOD(a, b) ((u32)(RuntimeU32Div((a), (b)) >> 32))

#define F32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define F8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define FP(p, off) (*(s16 **)((u8 *)(p) + (off)))

/* SOUND_EFFECT_0 of the sound stream: an echo. Keeps the last 15 blocks of both
 * channels in the 32 KB work area and mixes the oldest one into the new block; `state` (SoundEffectState) sets how loud, 0-127. `left`
 * and `right` are `count` bytes of 16-bit samples, changed in place. */
extern "C" void StreamEffectEcho(s16 *left, s16 *right, u32 count, int skip, u8 *state)
{
    u32 cur;
    u32 off;
    u32 nextOff;
    s32 mix;
    s32 keep;
    s16 *histL;
    s16 *histR;
    s16 *nextL;
    s16 *nextR;
    u32 i;

    if (skip != 0)
        return;
    if (state == 0)
        return;
    if (FP(state, 8) == 0 || FP(state, 0xc) == 0)
        return;
    F32(state, 0) = F32(state, 0) + 1;
    if (F32(state, 0) >= 15)
        F32(state, 0) = 0;
    cur = F32(state, 0);
    off = (cur * 0x444) >> 1;
    nextOff = (UMOD(cur + 1, 15) * 0x444) >> 1;
    mix = _s32_div_f(F8(state, 4) << 11, 0x7f) >> 1;
    keep = 0x1000 - mix;
    histL = FP(state, 8) + off;
    histR = FP(state, 0xc) + off;
    nextL = FP(state, 8) + nextOff;
    nextR = FP(state, 0xc) + nextOff;
    for (i = 0; i < (count >> 1); i++) {
        histL[i] = left[i];
        histR[i] = right[i];
        left[i] = (s16)((mix * nextL[i] + keep * histL[i]) / 4096);
        right[i] = (s16)((mix * nextR[i] + keep * histR[i]) / 4096);
    }
}
