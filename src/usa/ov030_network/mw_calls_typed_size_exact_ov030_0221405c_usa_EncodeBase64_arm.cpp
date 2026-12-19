/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EncodeBase64 ov030_0221405c_usa_EncodeBase64
#define EncodeBase64_data_0224f9e0 target_0224f9e0
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;

#pragma optimize_for_size off

extern "C" {
extern s8 *EncodeBase64_data_0224f9e0;
void MI_CpuFill8(void *, int, unsigned);
void MemCopyAsm(const void *, void *, unsigned);
}

// Base64-style encoder: each 3 input bytes become 4 table characters,
// with '*' padding. A null output returns the needed size.
extern "C" int EncodeBase64(const u8 *src, unsigned len, u8 *dst, unsigned dstSize) {
    int bits; int chars; const u8 *end; u8 *out; int remain; u8 buf[3];
    unsigned need = (len / 3) * 4 + ((len % 3) ? 4 : 0);
    if (dst == 0)
        return need;
    if (dstSize < need)
        return -1;
    end = src + len;
    out = dst;
    while (src != end) {
        remain = end - src;
        bits = remain * 8;
        chars = bits / 6 + ((bits % 6) ? 1 : 0);
        if (remain >= 3)
            remain = 3;
        MI_CpuFill8(buf, 0, 3);
        MemCopyAsm(src, buf, remain);
        out[0] = EncodeBase64_data_0224f9e0[buf[0] >> 2];
        if (chars < 2)
            out[1] = '*';
        else
            out[1] = EncodeBase64_data_0224f9e0[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)];
        if (chars < 3)
            out[2] = '*';
        else
            out[2] = EncodeBase64_data_0224f9e0[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)];
        if (chars < 4)
            out[3] = '*';
        else
            out[3] = EncodeBase64_data_0224f9e0[buf[2] & 0x3f];
        src += remain;
        out += 4;
    }
    return out - dst;
}

