/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeBase64 ov030_022141e4_usa_DecodeBase64
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;

extern "C" s32 DecodeBase64(const s8 *src, u32 len, u8 *dst, u32 cap)
{
    s32 bits;
    s32 outLen;
    u32 i;
    s32 n;
    u8 *out;
    s8 buf[4];

    if (len & 3) {
        return -1;
    }
    bits = 0;
    for (i = 0; i < len; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }
    outLen = bits / 8;
    if (dst == 0) {
        return outLen;
    }
    if (cap < (u32)outLen) {
        return -1;
    }
    if (len == 0) {
        return 0;
    }
    out = dst;
    do {
        s32 k;
        for (k = 0; k < 4; k++) {
            s32 c = src[k];
            if (c >= 'A' && c <= 'Z') {
                buf[k] = c - 'A';
            } else if (c >= 'a' && c <= 'z') {
                buf[k] = c - 'a' + 26;
            } else if (c >= '0' && c <= '9') {
                buf[k] = c - '0' + 52;
            } else if (c == '.') {
                buf[k] = 0x3e;
            } else if (c == '-') {
                buf[k] = 0x3f;
            } else {
                buf[k] = 0;
            }
        }
        out[0] = (u8)((buf[1] >> 4) | (buf[0] << 2));
        n = (out + 1) - dst;
        src += 4;
        if (n >= outLen) {
            break;
        }
        out[1] = (u8)((buf[2] >> 2) | (buf[1] << 4));
        n = (out + 2) - dst;
        if (n >= outLen) {
            break;
        }
        out[2] = (u8)(buf[3] | (buf[2] << 6));
        out += 3;
        n = out - dst;
    } while (n < outLen);
    return n;
}
