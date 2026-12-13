/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
s32 strncmp(void *, void *, u32);
extern u8 target_02252720[];
}

extern "C" s32 ov030_0220cbb4_usa_Function(void)
{
    u8 *p = *(u8 **)(target_02252720 + 0x10);
    u8 me = p[0xd13];
    u8 *base = p + 0x474;
    u8 n;
    u8 i;
    if (p[0xd0d] >= 6)
        return 1;
    n = p[0xd12];
    for (i = 0; i < n; i++) {
        if (i == me)
            continue;
        if (p[0x445 + i * 4] >= 6)
            continue;
        if (strncmp(base + me * 0xc0, base + i * 0xc0, *(u16 *)(p + i * 0xc0 + 0x47a)) == 0)
            return 2;
    }
    return 1;
}
