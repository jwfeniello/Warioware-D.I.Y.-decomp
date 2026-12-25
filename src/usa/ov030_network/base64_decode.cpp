#include "wwdiy/dwc_core.h"

extern "C" {
u32 codetovalue(u8);
}

/* Decodes Base64 text; returns the number of bytes, -1 if they do not fit. */
extern "C" s32 Base64Decode(const u8 *text, u8 *out, u32 length, u32 outSize)
{
    s32 whole;
    u32 total;
    s32 rest;
    u32 bits;
    s32 i;
    s32 k;
    u32 word;

    total = (length * 3) >> 2;
    if (outSize >= total) {
        rest = length & 3;
        whole = length - rest;
    } else {
        return -1;
    }
    for (i = 0; i < whole; i += 4) {
        bits = 0;
        for (k = 0; k < 4; k++)
            bits |= codetovalue(text[i + k]) << ((3 - k) * 6);
        word = bits;
        for (k = 0; k < 3; k++)
            out[i / 4 * 3 + k] = ((u8 *)&word)[2 - k];
    }
    if (rest != 0) {
        u32 all;

        bits = 0;
        all = 0;
        for (k = 0; k < rest; k++) {
            bits |= codetovalue(text[whole + k]) << ((3 - k) * 6);
            all |= bits;
        }
        for (k = 0; k < rest; k++)
            out[whole * 3 / 4 + k] = ((u8 *)&all)[2 - k];
    }
    return total;
}
