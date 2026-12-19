/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvAddress target_0220eba8
/* NAMES END */

typedef int s32;
typedef unsigned char u8;

extern "C" {
s32 target_0220cb6c(void);
s32 ConvAddress(u8 *);
s32 target_0207a9a8(s32 *, s32 *);
}

extern "C" s32 ov030_0220ec50_usa_Function(u8 *p)
{
    s32 t[2];
    u8 *q;
    s32 sum;
    if (p[0xd0d] >= 6)
        return p[0xd0d];
    q = p + (target_0220cb6c() << 8);
    sum = q[0xc8] + q[0xc9] + q[0xca] + q[0xcb];
    if (q[0xc0] != 0)
        return sum;
    if (sum == 0)
        return 0;
    t[1] = ConvAddress(q + 0xc8);
    t[0] = ConvAddress(q + 0xcc);
    return target_0207a9a8(&t[1], &t[0]);
}
