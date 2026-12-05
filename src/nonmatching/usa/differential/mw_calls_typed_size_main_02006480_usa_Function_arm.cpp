typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
u32 target_020b4174(u32 num, u32 den);
s32 target_020b3f68(s32 num, s32 den);
}

#define F32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define F8(p, off) (*(u8 *)((u8 *)(p) + (off)))

extern "C" void main_02006480_usa_Function(s16 *left, s16 *right, u32 count, int skip, u8 *state)
{
    u32 period;
    u32 *rate;
    u32 pos;
    s32 mix;
    s32 gain;
    int atEnd;
    int atMid;
    u32 half;
    u32 start;
    u32 i;

    if (skip != 0)
        return;
    if (state == 0)
        return;
    period = 15;
    rate = *(u32 **)(state + 0xc);
    if (rate != 0 && *rate != 0)
        period = target_020b4174(*rate * 60, 1000) + 1;
    F32(state, 0) = F32(state, 0) + 1;
    if (F32(state, 0) >= period * 2)
        F32(state, 0) = 0;
    pos = F32(state, 0);
    mix = target_020b3f68(F8(state, 4) << 11, 0x7f);
    atEnd = (pos == period * 2 - 1);
    atMid = (pos == period - 1);
    gain = (pos < period) ? 0x1000 : mix;
    half = count >> 1;
    start = half - 0x80;
    for (i = 0; i < half; i++) {
        if ((atEnd || atMid) && i > start) {
            u32 k = i - start;
            if (atMid)
                k = 0x80 - k;
            gain = mix + ((u32)((0x1000 - mix) * k) >> 7);
        }
        left[i] = (s16)((gain * left[i]) / 4096);
        right[i] = (s16)((gain * right[i]) / 4096);
    }
}
