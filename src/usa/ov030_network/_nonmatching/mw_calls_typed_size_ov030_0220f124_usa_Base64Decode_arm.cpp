/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Base64Decode ov030_0220f124_usa_Base64Decode
#define codetovalue target_0220f0b4
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" {
u32 codetovalue(u8);
}

/* Decodes Base64 text; returns the number of bytes, -1 if they do not fit. */
extern "C" s32 Base64Decode(const u8 *text, u8 *out, u32 length, u32 outSize)
{
    u32 total = (length * 3) >> 2;
    s32 rest, whole, i, group, k;

    if (outSize < total)
        return -1;
    rest = length & 3;
    whole = length - rest;
    for (i = 0, group = 0; i < whole; i += 4, group++) {
        u32 bits = 0;
        for (k = 0; k < 4; k++)
            bits |= codetovalue(text[i + k]) << ((3 - k) * 6);
        for (k = 0; k < 3; k++)
            out[group * 3 + k] = (u8)(bits >> ((2 - k) * 8));
    }
    if (rest != 0) {
        u32 all = 0;
        u32 bits = 0;
        for (k = 0; k < rest; k++) {
            bits |= codetovalue(text[whole + k]) << ((3 - k) * 6);
            all |= bits;
        }
        for (k = 0; k < rest; k++)
            out[(whole * 3) / 4 + k] = (u8)(all >> ((2 - k) * 8));
    }
    return total;
}
