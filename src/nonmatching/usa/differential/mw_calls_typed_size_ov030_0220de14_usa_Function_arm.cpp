typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" u8 ov030_0220de14_usa_Function(u8 *p)
{
    u8 count = 0;
    s32 i;
    for (i = 0; i < p[0xd12]; i++) {
        u8 *f = p + 0x447 + i * 4;
        if (p[0x444 + i * 4] == 0 &&
            *(u16 *)(p + i * 0xc0 + 0x4a6) - 1 != (*f & 0x7f)) {
            *f &= ~0x80;
            count++;
        } else {
            *f |= 0x80;
        }
    }
    return count;
}
