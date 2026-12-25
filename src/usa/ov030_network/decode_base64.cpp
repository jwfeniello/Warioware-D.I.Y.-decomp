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
        s8 *value = values;
        for (s32 k = 0; k < 4; k++, value++) {
            s32 c = text[k];
            if (c >= 'A' && c <= 'Z') {
                *value = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                *value = c - 'a' + 26;
            } else if (c >= '0' && c <= '9') {
                *value = c - '0' + 52;
            } else if (c == '.') {
                *value = 62;
            } else if (c == '-') {
                *value = 63;
            } else {
                *value = 0;
            }
        }
        out[0] = (values[0] << 2) | (values[1] >> 4);
        written = (out + 1) - dst;
        text += 4;
        if (written >= total) {
            break;
        }
        out[1] = (values[1] << 4) | (values[2] >> 2);
        written = (out + 2) - dst;
        if (written >= total) {
            break;
        }
        out[2] = (values[2] << 6) | values[3];
        out += 3;
        written = out - dst;
    } while (written < total);
    return written;
}
