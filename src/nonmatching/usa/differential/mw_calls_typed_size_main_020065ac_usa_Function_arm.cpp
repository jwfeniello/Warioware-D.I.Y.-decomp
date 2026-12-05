typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 target_020b3f68(s32 num, s32 den);
}

#define F32(p, off) (*(u32 *)((u8 *)(p) + (off)))
#define F8(p, off) (*(u8 *)((u8 *)(p) + (off)))
#define FP(p, off) (*(s16 **)((u8 *)(p) + (off)))

extern "C" void main_020065ac_usa_Function(s16 *left, s16 *right, u32 count, int skip, u8 *state)
{
    s32 mix;
    s32 keep;
    s32 echo;
    u32 off;
    s16 *hist;
    u32 i;

    if (skip != 0)
        return;
    if (state == 0 || FP(state, 8) == 0)
        return;
    F32(state, 0) = F32(state, 0) + 1;
    if (F32(state, 0) >= 15)
        F32(state, 0) = 0;
    mix = target_020b3f68(F8(state, 4) << 12, 0x7f);
    off = (count * F32(state, 0)) >> 1;
    keep = 0x1000 - mix;
    hist = FP(state, 8);
    echo = target_020b3f68(mix * 0x46, 0x64);
    hist += off;
    for (i = 0; i < (count >> 1); i++) {
        left[i] = (s16)((echo * hist[i] + keep * left[i]) / 4096);
        right[i] = (s16)((echo * hist[i] + keep * right[i]) / 4096);
    }
}
