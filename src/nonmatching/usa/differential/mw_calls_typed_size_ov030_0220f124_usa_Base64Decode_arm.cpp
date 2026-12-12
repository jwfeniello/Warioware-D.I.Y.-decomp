/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Base64Decode ov030_0220f124_usa_Base64Decode
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
u32 target_0220f0b4(u8);
}

extern "C" s32 Base64Decode(const u8 *src, u8 *dst, u32 len, u32 cap)
{
    u32 out = (len * 3) >> 2;
    s32 rem, full, i, j, k;
    if (cap < out)
        return -1;
    rem = len & 3;
    full = len - rem;
    for (i = 0, j = 0; i < full; i += 4, j++) {
        u32 v = 0;
        for (k = 0; k < 4; k++)
            v |= target_0220f0b4(src[i + k]) << ((3 - k) * 6);
        for (k = 0; k < 3; k++)
            dst[j * 3 + k] = (u8)(v >> ((2 - k) * 8));
    }
    if (rem != 0) {
        u32 acc = 0;
        u32 v = 0;
        for (k = 0; k < rem; k++) {
            v |= target_0220f0b4(src[full + k]) << ((3 - k) * 6);
            acc |= v;
        }
        for (k = 0; k < rem; k++)
            dst[(full * 3) / 4 + k] = (u8)(acc >> ((2 - k) * 8));
    }
    return out;
}
