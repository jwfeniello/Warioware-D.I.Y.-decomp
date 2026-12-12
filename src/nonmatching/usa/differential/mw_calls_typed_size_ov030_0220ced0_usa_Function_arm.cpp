/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
s32 strncmp(void *, void *, u32);
s32 target_0220cdc0(u8 *, u8 *);
}

extern "C" s32 ov030_0220ced0_usa_Function(u8 *a, u8 *b)
{
    s32 i, n;
    u16 key;
    if (*(u16 *)(a + 0xa) == 0x20) {
        s32 r = target_0220cdc0(a, b);
        if (r > 0)
            return r;
    }
    n = b[0xd12];
    key = *(u16 *)(a + 0xa);
    for (i = 0; i < n; i++) {
        if (key == *(u16 *)(b + i * 0xc0 + 0x47a)) {
            if (strncmp(a + 0xc, b + i * 0xc0 + 0x47c, key) == 0)
                return b[0x445 + i * 4];
        }
    }
    return -1;
}
