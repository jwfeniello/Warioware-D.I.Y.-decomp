typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define COPY_NAME(src, tag)                         \
    do {                                            \
        u8 n = 0;                                   \
        u8 c;                                       \
        while ((c = (src)[n]) != 0) {               \
            out[4 + n] = c;                         \
            n++;                                    \
            if (n >= 0x20)                          \
                break;                              \
        }                                           \
        if (n != 0) {                               \
            out[3] = n;                             \
            out[1] = (tag);                         \
            count++;                                \
            out += 0x24;                            \
        }                                           \
    } while (0)

extern "C" u8 ov030_0220dd0c_usa_Function(u8 *p)
{
    u8 count = 0;
    u8 *out = p + 0x300;
    s32 i;
    for (i = 0; i < 3; i++) {
        u8 *q = p + i * 0x100;
        u32 v = p[0xd0c] & 0xf;
        if (v != 0 && v != (u32)(i + 1))
            continue;
        if (q[0xe7] == 0xff)
            continue;
        COPY_NAME(q + 0x40, i);
        if (q[0xe7] == 1)
            COPY_NAME(q + 0x60, i + 3);
    }
    return count;
}
