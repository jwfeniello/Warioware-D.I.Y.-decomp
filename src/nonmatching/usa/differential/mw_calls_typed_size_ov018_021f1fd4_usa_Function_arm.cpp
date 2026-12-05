typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define FS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Pt {
    s32 x;
    s32 y;
};

extern "C" void *target_0200c3cc(void *, s32);
extern "C" void target_02038880(void *, s32, s32, s32, s32, s32, s32, s32, s32, void *, void *, s32, s32, s32,
                                s32, s32, s32);
extern "C" void target_0203822c(void *, void *, Pt, Pt, Pt, Pt);
extern "C" void target_02039324(void *, void *);
extern "C" void target_0203956c(void *, void *, s32);
extern "C" void target_021deb10(void *);
extern "C" void target_021def24(void *);
extern "C" void target_020956d8(void *, void *, s32);
extern "C" void target_021f4d20(void *, s32, s32);
extern "C" void target_021f4ca0(void *, s32, s32);
extern "C" void target_021f4ce0(void *, s32, s32);
extern "C" void target_0200aa2c(void *, s32);
extern "C" void target_0200aa6c(void *, s32);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200ef44(void *, s32, s32);
extern "C" void target_0200f084(void *, s32, s32, s32, s32);
extern "C" void target_02039834(void *);

extern "C" u8 target_021a2760[];
extern "C" u8 target_0220a244[];
extern "C" u8 *target_021a2c1c;
extern "C" u8 target_0220ae9e[];
extern "C" u8 target_0220aea0[];
extern "C" u8 target_0220b09e[];
extern "C" u8 target_0220b0a0[];
extern "C" u8 target_0220ad1c[];

#define KIND F32(a, 0x209ec)

/* Point from the layout table, y shifted up by 0x70. */
#define MKPT(p, off)                                   \
    do {                                               \
        (p).x = F32(target_0220a244, (off));           \
        (p).y = F32(target_0220a244, (off) + 4) - 0x70; \
    } while (0)

#define TAIL()                                                    \
    do {                                                          \
        F8(a, 0x1c5d0) = 1;                                       \
        if (F8(a, 0x1c5d2) != 0) {                                \
            target_0200aa2c(a + 0xddbc, 0xb0);                    \
            FS16(a, 0xdd0a) = KIND * 0x14 + 0x46;                 \
        } else {                                                  \
            target_0200aa2c(a + 0xddbc, 0xae);                    \
            FS16(a, 0xdd0a) = 0x6e;                               \
        }                                                         \
    } while (0)

#define COPYLOOP(dst, src)                                                        \
    do {                                                                          \
        for (i = 0; i < target_021a2c1c[6]; i++)                                  \
            F8(a + i, dst) = F8(target_021a2c1c + i * 0x114 + KIND, src);         \
        F8(a, 0x2244b) = 1;                                                       \
        target_020956d8(target_021a2c1c, a + 0x20a64, 0x19e7);                   \
    } while (0)

extern "C" void ov018_021f1fd4_usa_Function(u8 *a)
{
    s32 row = (F32(a, 0x1c5f0) + 1) / 32;
    s32 i, v, k, n;
    void *res;
    s16 x, y;
    Pt p0, p1, p2, p3;

    switch (F32(a, 0x209f0)) {
    case 0:
        k = KIND;
        res = target_0200c3cc(target_021a2760, k == 4 ? 0x160006 : 0x16000a);
        n = k == 4 ? 6 : 4;
        target_02038880(a, 1, 0, 0x1e, 0x15, 7, 1, 0x12, 2, a + 0x2500, res, 0x220, n, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x150);
        MKPT(p1, 0x148);
        MKPT(p2, 0x2a8);
        MKPT(p3, 0x2a0);
        target_0203822c(a, a + 0x25a8, p0, p1, p2, p3);
        k = KIND;
        v = F8(target_021a2c1c + row * 0x114 + k, 0x111);
        target_02039324(a, target_0200c3cc(target_021a2760, 0x130008 + v + (k == 4 ? 0x30 : 0)));
        F32(a, 0xa814) = row;
        F32(a, 0xa818) = KIND;
        F8(a, 0xa81c) = v;
        target_021deb10(a + 0x25a8);
        if (KIND == 4)
            target_021def24(a + 0x25a8);
        COPYLOOP(0x20a00, 0x111);
        target_021f4d20(a, (u8)KIND, v);
        TAIL();
        if (F8(a, 0x22459) == 0)
            target_02039834(a);
        break;
    case 1:
        res = target_0200c3cc(target_021a2760, 0x16000b);
        target_02038880(a, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, a + 0x2500, res, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x130);
        MKPT(p1, 0x128);
        MKPT(p2, 0x88);
        MKPT(p3, 0x260);
        target_0203822c(a, a + 0x1a3d4, p0, p1, p2, p3);
        F32(a, 0x209f8) = F8(target_021a2c1c + row * 0x114 + KIND, 0x107);
        target_0203956c(a, target_0200c3cc(target_021a2760, F32(a, 0x209f8) + 0x13004e), 0);
        v = F32(a, 0x209f8);
        target_0200ef44(a + 0x1abdc, FS16(target_0220ae9e, v << 6), FS16(target_0220aea0, v << 6));
        target_0200aa2c(a + 0x1ae14, (s16)(F32(a, 0x209f8) + 0x6a));
        v = F32(a, 0x209f8);
        if (v != 0) {
            target_0200aa2c(a + 0x1af84, (s16)(v + 0x6e));
            target_0200ea20(a + 0x1aebc, 1);
        } else {
            target_0200ea20(a + 0x1aebc, 0);
        }
        COPYLOOP(0x20a18, 0x107);
        target_021f4ca0(a, (u8)KIND, (u8)F32(a, 0x209f8));
        TAIL();
        break;
    case 2:
        res = target_0200c3cc(target_021a2760, 0x160005);
        target_02038880(a, 6, 4, 0x14, 0x10, 8, 6, 0x10, 2, a + 0x2500, res, 0x220, 0, 1, 2, 0xb, 0xc);
        MKPT(p0, 0x250);
        MKPT(p1, 0x240);
        MKPT(p2, 0x228);
        MKPT(p3, 0x218);
        target_0203822c(a, a + 0x1b02c, p0, p1, p2, p3);
        F32(a, 0x209fc) = F8(target_021a2c1c + row * 0x114 + KIND, 0x10c);
        target_0203956c(a, target_0200c3cc(target_021a2760, F32(a, 0x209fc) + 0x130001), 0);
        v = F32(a, 0x209fc);
        target_0200ef44(a + 0x1b834, FS16(target_0220b09e, v << 6), FS16(target_0220b0a0, v << 6));
        FS16(a, 0x1bb28) = FS16(a + F32(a, 0x209fc) * 0x170, 0x1b118);
        v = FS16(a, 0x1bc54);
        if (F32(a, 0x1c5cc) == 1) {
            switch (v) {
            case 0x62:
            case 0x66:
            case 0x68:
                target_0200aa6c(a + 0x1bbdc, 0x64);
                break;
            case 0x63:
            case 0x67:
            case 0x69:
                target_0200aa6c(a + 0x1bbdc, 0x65);
                break;
            }
        } else {
            switch (v) {
            case 0x64:
            case 0x66:
            case 0x68:
                target_0200aa6c(a + 0x1bbdc, 0x62);
                break;
            case 0x65:
            case 0x67:
            case 0x69:
                target_0200aa6c(a + 0x1bbdc, 0x63);
                break;
            }
        }
        COPYLOOP(0x20a30, 0x10c);
        target_021f4ce0(a, (u8)KIND, (u8)F32(a, 0x209fc));
        TAIL();
        break;
    }
    y = FS16(target_0220ad1c, 0x44);
    x = FS16(target_0220ad1c, 0x42);
    target_0200f084(a + 0xabec, x, y, 8, 4);
    target_0200f084(a + 0xb114, x, (s16)(y + 0x20), 8, 4);
    F8(a, 0x1c5d1) = 0;
}
