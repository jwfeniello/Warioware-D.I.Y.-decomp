typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" {
extern s32 target_021a2bec;
extern s32 target_021a2c34;
extern s32 target_021cb854[];
extern u8 target_021a2d24[];
extern u8 target_021b5d24[];
extern u8 target_021e5540[];
extern u8 *target_021cb850;
extern u8 target_021a2d4c[];
extern u8 target_021a2d5f[];
extern s32 target_021a2c24;
extern u8 target_0219f920[];
extern u8 target_021b5e14[];
extern s32 target_021a2bf0;
extern u8 target_021a2760[];
extern u8 target_021c3d24[];
void target_0202b244(u8 *, u8 *, s32);
s32 target_0202da58(u8 *);
void target_02037bd4(u8 *, u8 *, s32, s32, s32);
void target_02012198(u8 *, s32, s32, s32, s32);
void target_020956d8(u8 *, u8 *, s32);
void target_0202b2c0(u8 *);
void target_0202b26c(u8 *, u8 *, s32);
void target_0202e7c0(u8 *);
void target_0202e96c(u8 *, u8 *, u16, s32);
void target_02031ebc(u8 *);
void target_02031f18(u8 *, u8 *, u16, s32);
void target_020320d0(u8 *);
void target_020320e8(u8 *, u8 *, u16, s32);
void target_020075e0(u8 *, u8 *);
void target_0200f274(u8 *, s32);
void target_0200ee2c(u8 *, s32);
void target_0200ea20(u8 *, s32);
void target_0200e4a4(u8 *);
u8 *target_0200c3cc(u8 *, s32);
void target_020176c4(u8 *, u8 *);
}

#define SETCB(src)                                         \
    do {                                                   \
        W(s, 0x2faf8) = W(target_021e5540, (src));         \
        W(s, 0x2fafc) = W(target_021e5540, (src) + 4) - 0x70; \
    } while (0)

extern "C" void ov008_021e10b8_usa_Function(u8 *s, u8 *w)
{
    if ((s[0x2595c] >> 3) & 1) {
        s[0x58] |= 0x80;
        target_021c3d24[0x605] = (u8)W(s, 0x2fb20);
        target_02037bd4(s, w, 0, 1, 0);
        target_02012198(s + 0x2fa44, 2, 0x10, 1, 1);
        SETCB(0x158);
        return;
    }
    target_021cb854[target_021a2c34] = target_021a2bec;
    target_0202b244(target_021a2d24, s + 0x24c8 + (target_021a2bec << 16), target_021a2c34);
    if (target_0202da58(s + 0x24c8 + (target_021a2bec << 16)) != 0) {
        target_02037bd4(s, w, 0, 1, 0);
        target_02012198(s + 0x2fa44, 2, 0x10, 1, 1);
        target_021b5d24[0xa5] = 0;
        H(target_021b5d24, 0xd8) = 0;
        switch (target_021a2c34) {
        case 0: SETCB(0x70); break;
        case 1: SETCB(0x140); break;
        case 2: SETCB(0x50); break;
        }
        target_021cb850[0x47] = 0;
        target_020956d8(target_021a2d4c, target_021cb850 + 0x35, 0x13);
        target_021cb850[0x5a] = 0;
        target_020956d8(target_021a2d5f, target_021cb850 + 0x48, 0x13);
        target_0202b2c0(target_021a2d24);
        target_0202b26c(target_021a2d24, target_021b5d24, target_021a2c34);
        target_021a2c24 = 0;
        return;
    }
    target_02037bd4(s, w, 0, 1, 0);
    target_0202b2c0(target_021a2d24);
    switch (target_021a2c34) {
    case 0:
        target_0202e7c0(target_021b5d24);
        target_0202e96c(target_021b5d24, target_021a2d24 + 0x56, UH(target_021a2d24, 0x54), W(target_021a2d24, 0x50));
        target_020075e0(target_0219f920, target_021b5e14);
        break;
    case 1:
        target_02031ebc(target_021b5d24);
        target_02031f18(target_021b5d24, target_021a2d24 + 0x56, UH(target_021a2d24, 0x54), W(target_021a2d24, 0x50));
        target_020075e0(target_0219f920, target_021b5e14);
        break;
    case 2:
        target_020320d0(target_021b5d24);
        target_020320e8(target_021b5d24, target_021a2d24 + 0x56, UH(target_021a2d24, 0x54), W(target_021a2d24, 0x50));
        target_020075e0(target_0219f920, target_021b5e14);
        break;
    }
    s[0x58] |= 0x80;
    target_0200f274(s + 0x38, 8);
    W(s, 0xec) = W(target_021e5540, 0xa0);
    W(s, 0xf0) = W(target_021e5540, 0xa4) - 0x70;
    s[0xcb0] &= ~1;
    target_021a2bf0 = 7;
    target_0200ee2c(s + 0x237ec, 0);
    target_0200ea20(s + 0x23acc, 1);
    target_0200e4a4(s + 0x23acc);
    target_0200ee2c(s + 0x23acc, 1);
    target_0200ee2c(s + 0x2464c, 0);
    s[0x24228] &= ~1;
    u8 *r = target_0200c3cc(target_021a2760, target_021a2c34 + 0x40000);
    target_020176c4(s + 0x22e4, r);
    target_0202b2c0(target_021a2d24);
    target_0202b26c(target_021a2d24, target_021b5d24, target_021a2c34);
}
