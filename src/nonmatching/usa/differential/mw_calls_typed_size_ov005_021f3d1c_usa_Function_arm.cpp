typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Pair { u32 a; u32 b; };

extern "C" u8 *target_021a2b90;
extern "C" u8 target_021a2760[];
extern "C" s8 target_02203aec[];
extern "C" s8 target_02203af8[];
extern "C" s32 target_02204fa4;
extern "C" Pair target_020bfc00;

extern "C" void target_021f5b2c(u8 *p, s32 a);
extern "C" void target_0200ea20(void *p, s32 a);
extern "C" void target_02201a5c(u8 *p, void *o, s32 a, s32 b);
extern "C" void target_021f3868(u8 *p, void *o);
extern "C" void target_0200e360(void *o);
extern "C" void target_0200ac00(void *o);
extern "C" void target_021f57c4(u8 *p);
extern "C" void target_021f5970(u8 *p);
extern "C" void target_021f5654(u8 *p);
extern "C" s32 target_020b3f68(s32 a, s32 b);
extern "C" void target_021f5310(u8 *p, s32 a);
extern "C" void target_0200aa2c(void *o, s32 a);
extern "C" void target_021f6de4(u8 *p);
extern "C" void target_021f473c(u8 *p, s32 a);
extern "C" void target_021fa784(u8 *p, s32 a);
extern "C" void target_022025a8(u8 *p, s32 a);
extern "C" void target_021f43c0(u8 *p, s32 a);
extern "C" s32 target_021f5b68(u8 *p, s32 a);
extern "C" s32 target_021f5cd0(u8 *p, s32 a);
extern "C" void target_0220185c(u8 *p, s32 a, s32 b, s32 c);
extern "C" void target_02201b00(u8 *p, void *o, Pair s);
extern "C" void *target_0200c3cc(void *o, u32 id);
extern "C" void target_021fc71c(u8 *p, void *r, s32 b);

#define G target_021a2b90
#define GS32(g, o) (*(s32 *)((g) + (o)))
#define GU32(g, o) (*(u32 *)((g) + (o)))
#define S16(o) (*(s16 *)(p + (o)))
#define SLOT(i) (p + 0x11bcc + (i) * 0x170)

extern "C" void ov005_021f3d1c_usa_Function(u8 *p, s32 a, s32 b, s32 c)
{
    u8 buf[24];
    s32 val;
    u32 id;
    s32 flag;
    s32 i;
    u8 *g;

    g = G;
    if (a == GS32(g, 0xf64))
        return;
    GS32(g, 0xf64) = a;
    if (b == 0) {
        GS32(G, 0xf68) = 0;
        GS32(G, 0xf6c) = 0;
        GS32(G, 0xf70) = 0;
        GS32(G, 0xf98) = 0;
        GS32(G, 0xf78) = 0;
        target_021f5b2c(p, -1);
    }
    val = 1;
    flag = 0;
    id = 0;
    for (i = 0; i < 24; i++) {
        target_0200ea20(SLOT(i), 0);
        buf[i] = 0;
    }
    for (i = 6; i < 9; i++) {
        target_0200ea20(SLOT(i), 1);
        target_02201a5c(p, SLOT(i), 0, 1);
    }
    target_02201a5c(p, SLOT(GS32(G, 0xf64) + 6), 1, c == 0);
    g = G;
    switch (GS32(g, 0xf64)) {
    case 0: {
        s32 v = GS32(g, 0x15c8);
        buf[4] = v > 0;
        buf[9] = 1;
        GS32(g, 0xf9c) = v;
        g = G;
        val = 0x32;
        id = g[0x1042] ? 0x7002e : 0x7002d;
        break;
    }
    case 1: {
        s32 v = GS32(g, 0x1680);
        buf[9] = 1;
        buf[4] = v > 0;
        GS32(g, 0xf9c) = v;
        g = G;
        val = 0x1e;
        id = GS32(g, 0xf9c) ? 0x70022 : 0x70024;
        break;
    }
    case 2: {
        u32 n = GU32(g, 0x1738);
        flag = 1;
        buf[5] = n != 0;
        if (n != 0) {
            s32 y = (n - 1) * 0x2b + 0x21;
            u32 j;
            for (j = 0; j < GU32(G, 0x1738); j++) {
                buf[j + 2] = 1;
                if (c == 0) {
                    *(s16 *)(p + (j + 2) * 0x170 + 0x11be0) = y;
                    y -= 0x2b;
                }
            }
            if (c == 0) {
                u8 *o = p + 0x11eac + GS32(G, 0xf94) * 0x170;
                target_021f3868(p, o);
                target_0200e360(o);
                target_0200ac00(o + 0xc8);
            } else {
                target_021f57c4(p);
                target_021f5970(p);
            }
        } else {
            if (c == 0)
                target_021f5654(p);
            target_021f57c4(p);
            target_021f5970(p);
        }
        g = G;
        GS32(g, 0xf9c) = GS32(g, GS32(g, 0xf94) * 4 + 0x1a58);
        g = G;
        val = 0x18;
        id = GS32(g, 0xf9c) ? 0x7002a : 0x7002b;
        break;
    }
    }
    {
        u8 *h = G;
        s32 k = GS32(h, 0xf64);
        s32 d = target_02203aec[k];
        s32 q = target_020b3f68(d + GS32(h, 0xf9c) - 1, d) - (target_02203af8[k] - 1);
        GS32(g, 0xf98) = (target_02204fa4 < q) ? q : target_02204fa4;
        h = G;
        GS32(h, 0xf98) = (val < GS32(h, 0xf98)) ? val : GS32(h, 0xf98);
    }
    if (b == 0) {
        target_021f5310(p, GS32(G, 0xf8c));
    } else {
        u8 *h = G;
        s32 x = GS32(h, 0xf8c);
        s32 s = (s16)(x + 0x54);
        if (GS32(h, 0xf64) == 1 && x == 2)
            s = 0x57;
        target_0200aa2c(p + 0x12984, s);
    }
    for (i = 10; i <= 23; i++)
        buf[i] = 1;
    S16(0x12bb2) = (GS32(G, 0xf64) == 2) ? 0x62 : 0x3f;
    {
        s32 r = S16(0x12d22);
        s32 l = S16(0x12bb2);
        S16(0x12a42) = (l + r) / 2;
        S16(0x12a48) = (r - l) / 2;
    }
    target_021f6de4(p);
    for (i = 0; i < 24; i++) {
        if (buf[i] != 0)
            target_0200ea20(SLOT(i), 1);
    }
    target_0200ea20(p + 0x174b4, GS32(G, 0xf64) == 2);
    target_021f473c(p, flag);
    if (flag != 0)
        target_021f5654(p);
    target_021fa784(p, GS32(G, 0xf64) + 0x10);
    target_0200ea20(p + 0x6bec, 0);
    target_0200ea20(p + 0x6cc4, 0);
    target_0200ea20(p + 0x6d9c, 0);
    p[0x25dc] = 1;
    target_022025a8(p, target_02203aec[GS32(G, 0xf64)] == 1 ? 10 : 9);
    if (b == 0) {
        target_021f43c0(p, -1);
    } else {
        if (GS32(G, 0xf84) >= 0) {
            s32 r = target_021f5b68(p, GS32(G, 0xf84));
            target_0220185c(p, 0x10, target_021f5cd0(p, r) == 0, 1);
            target_0220185c(p, 0x11, GS32(G, 0xf64) == 1, 1);
            target_02201b00(p, p + 0x14694 + GS32(G, 0xf84) * 0x170, target_020bfc00);
        } else {
            target_0220185c(p, 0x10, 0, 1);
        }
        if (S16(0x22c14) != 0) {
            s32 t = GS32(G, 0xf84);
            target_021f5b2c(p, -1);
            target_021f43c0(p, t);
        }
    }
    target_021fc71c(p, target_0200c3cc(target_021a2760, id), 0);
}
