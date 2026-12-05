typedef unsigned char u8;
typedef signed char s8;

#pragma optimize_for_size off

extern "C" {
extern s8 *target_0224f9e0;
void target_0209561c(void *, int, unsigned);
void target_020956d8(const void *, void *, unsigned);
}

// Base64-style encoder: each 3 input bytes become 4 table characters,
// with '*' padding. A null output returns the needed size.
extern "C" int ov030_0221405c_usa_EncodeBase64(const u8 *src, unsigned len, u8 *dst, unsigned dstSize) {
    unsigned need = (len / 3) * 4 + ((len % 3) ? 4 : 0);
    if (dst == 0)
        return need;
    if (dstSize < need)
        return -1;
    const u8 *end = src + len;
    u8 *out = dst;
    while (src != end) {
        int remain = end - src;
        int bits = remain * 8;
        int chars = bits / 6 + ((bits % 6) ? 1 : 0);
        if (remain >= 3)
            remain = 3;
        u8 buf[3];
        target_0209561c(buf, 0, 3);
        target_020956d8(src, buf, remain);
        out[0] = target_0224f9e0[buf[0] >> 2];
        out[1] = chars < 2 ? '*' : target_0224f9e0[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)];
        out[2] = chars < 3 ? '*' : target_0224f9e0[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)];
        out[3] = chars < 4 ? '*' : target_0224f9e0[buf[2] & 0x3f];
        src += remain;
        out += 4;
    }
    return out - dst;
}
