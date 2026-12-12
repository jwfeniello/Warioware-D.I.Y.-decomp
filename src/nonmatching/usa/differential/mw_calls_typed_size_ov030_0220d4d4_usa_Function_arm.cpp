/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
s32 strncmp(void *, void *, u32);
s32 target_0220cdc0(u8 *);
s32 target_0220db74(u8 *);
}

extern "C" u8 ov030_0220d4d4_usa_Function(u8 *p)
{
    u8 *rec = p + 0x470 + p[0xd13] * 0xc0;
    s32 res = 0;
    s32 cnt, i;
    if (((p[0xd0c] >> 6) & 3) == 0) {
        cnt = 0;
        if (*(u16 *)(rec + 0xa) == 0x20) {
            res = target_0220cdc0(rec);
            if (res > 0)
                cnt++;
            else
                res = 0;
        } else if (*(u16 *)(rec + 0xa) == 8) {
            res = target_0220db74(rec);
            if (res != 0)
                cnt++;
            else
                res = 0;
        }
        for (i = 0; i < p[0xd10]; i++) {
            u8 *e = p + i * 0x24;
            u16 key = *(u16 *)(rec + 0xa);
            if (key == e[0x303] && strncmp(rec + 0xc, e + 0x304, key) == 0) {
                if (cnt == 0) {
                    res = e[0x301];
                } else {
                    e[0x300] = (e[0x300] & ~0xf0) | 0x10;
                    p[0xd0c] = (p[0xd0c] & ~0xc0) | 0x40;
                }
                cnt++;
            }
        }
    } else {
        cnt = 0;
        for (i = 0; i < p[0xd10]; i++) {
            u8 *e = p + 0x300 + i * 0x24;
            u8 b = e[0];
            if (((b >> 4) & 0xf) == 1) {
                if (cnt == 0) {
                    e[0] = b & ~0xf0;
                    res = e[1];
                }
                cnt++;
            }
        }
        if (cnt == 1)
            p[0xd0c] &= ~0xc0;
    }
    return (u8)res;
}
