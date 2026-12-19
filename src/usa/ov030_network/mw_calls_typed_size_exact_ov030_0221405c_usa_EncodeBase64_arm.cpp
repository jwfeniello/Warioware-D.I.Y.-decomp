/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EncodeBase64 ov030_0221405c_usa_EncodeBase64
#define EncodeBase64_data_0224f9e0 target_0224f9e0
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

#pragma optimize_for_size off

extern "C" {
extern s8 *EncodeBase64_data_0224f9e0;     /* the 64 characters */
void MI_CpuFill8(void *, int, unsigned);
void MI_CpuCopy8(const void *, void *, unsigned);
}

/* Base64 with '*' instead of '=' at the end; returns the length, -1 if it
 * does not fit. Without an output buffer it returns the length needed. */
extern "C" int EncodeBase64(const u8 *src, unsigned length, u8 *dst, unsigned dstSize) {
    int bits; int chars; const u8 *end; u8 *out; int rest; u8 group[3];
    unsigned needed = (length / 3) * 4 + ((length % 3) ? 4 : 0);
    if (dst == 0)
        return needed;
    if (dstSize < needed)
        return -1;
    end = src + length;
    out = dst;
    while (src != end) {
        rest = end - src;
        bits = rest * 8;
        chars = bits / 6 + ((bits % 6) ? 1 : 0);
        if (rest >= 3)
            rest = 3;
        MI_CpuFill8(group, 0, 3);
        MI_CpuCopy8(src, group, rest);
        out[0] = EncodeBase64_data_0224f9e0[group[0] >> 2];
        if (chars < 2)
            out[1] = '*';
        else
            out[1] = EncodeBase64_data_0224f9e0[((group[0] << 4) & 0x3f) | (group[1] >> 4)];
        if (chars < 3)
            out[2] = '*';
        else
            out[2] = EncodeBase64_data_0224f9e0[((group[1] << 2) & 0x3f) | (group[2] >> 6)];
        if (chars < 4)
            out[3] = '*';
        else
            out[3] = EncodeBase64_data_0224f9e0[group[2] & 0x3f];
        src += rest;
        out += 4;
    }
    return out - dst;
}
