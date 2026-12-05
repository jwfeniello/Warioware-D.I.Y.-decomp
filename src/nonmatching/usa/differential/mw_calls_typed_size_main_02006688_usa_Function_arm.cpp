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
#define FP(p, off) (*(s16 **)((u8 *)(p) + (off)))
#define CLAMP16(v) ((v) > 0x7fff ? 0x7fff : ((v) < -0x8000 ? -0x8000 : (v)))

extern "C" void main_02006688_usa_Function(s16 *left, s16 *right, u32 count, int skip, u8 *state)
{
    u32 level;
    s32 drive;
    s32 volume;
    s32 feedback;
    u32 off;
    u32 *rate;
    s16 *hist;
    u32 i;

    if (skip != 0)
        return;
    if (state == 0 || FP(state, 8) == 0)
        return;
    F32(state, 0) = F32(state, 0) + 1;
    if (F32(state, 0) >= 15)
        F32(state, 0) = 0;
    level = F8(state, 4);
    drive = target_020b3f68((level * 3) << 14, 0x7f) + 0x8000;
    volume = target_020b3f68((0x7f - level) * 0x19a, 0x7f) + 0x99 + 0x100;
    rate = *(u32 **)(state + 0xc);
    off = (count * F32(state, 0)) >> 1;
    if (rate != 0 && *rate != 0)
        volume = target_020b4174(*rate << 12, 0xfa);
    hist = FP(state, 8);
    feedback = target_020b3f68(drive, 0x50);
    hist += off;
    for (i = 0; i < (count >> 1); i++) {
        s32 l = (drive * left[i]) / 4096;
        s32 r = (drive * right[i]) / 4096;
        l = CLAMP16(l);
        r = CLAMP16(r);
        left[i] = (s16)((volume * (l + (feedback * hist[i]) / 4096)) / 4096);
        right[i] = (s16)((volume * (r + (feedback * hist[i]) / 4096)) / 4096);
    }
}
