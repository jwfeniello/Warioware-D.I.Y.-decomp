/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeBase64 ov030_022141e4_usa_DecodeBase64
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Decodes EncodeBase64's text ('.' and '-' are 62 and 63, '*' fills up).
 * Returns the length, -1 if the text is cut off or does not fit; without an
 * output buffer, the length needed. */
extern "C" s32 DecodeBase64(const s8 *text, u32 length, u8 *dst, u32 dstSize)
{
    s32 bits;
    s32 total;
    u32 i;
    s32 written;
    u8 *out;
    s8 values[4];

    if (length & 3) {
        return -1;
    }
    bits = 0;
    for (i = 0; i < length; i++) {
        if (text[i] != '*') {
            bits += 6;
        }
    }
    total = bits / 8;
    if (dst == 0) {
        return total;
    }
    if (dstSize < (u32)total) {
        return -1;
    }
    if (length == 0) {
        return 0;
    }
    out = dst;
    do {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 c = text[k];
            if (c >= 'A' && c <= 'Z') {
                values[k] = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                values[k] = c - 'a' + 26;
            } else if (c >= '0' && c <= '9') {
                values[k] = c - '0' + 52;
            } else if (c == '.') {
                values[k] = 0x3e;
            } else if (c == '-') {
                values[k] = 0x3f;
            } else {
                values[k] = 0;
            }
        }
        out[0] = (u8)((values[1] >> 4) | (values[0] << 2));
        written = (out + 1) - dst;
        text += 4;
        if (written >= total) {
            break;
        }
        out[1] = (u8)((values[2] >> 2) | (values[1] << 4));
        written = (out + 2) - dst;
        if (written >= total) {
            break;
        }
        out[2] = (u8)(values[3] | (values[2] << 6));
        out += 3;
        written = out - dst;
    } while (written < total);
    return written;
}
