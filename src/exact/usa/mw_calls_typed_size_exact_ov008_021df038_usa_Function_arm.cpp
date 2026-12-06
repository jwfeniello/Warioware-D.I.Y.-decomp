typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void target_021dfc30(u8 *);
void target_02035678(u8 *);
void target_0200c2e0(u8 *, s32);
void target_02003b50(u8 *);
void target_02003e9c(u8 *);
void target_0200136c(u8 *);
void target_02007f08(u8 *, s32, u8 *, s32);
void target_020088e0(s32, u8 *, s32, s32);
void target_0200aff0(s32, u8 *, s32, s32);
void target_02009b20(u8 *);
void target_02008d08(u8 *, s32);
void target_02009b8c(u8 *);
void target_02009380(u8 *, u8 *, s32, s32);
void target_0200274c(void *);
void *target_0200b288(u8 *, u8 *, s32);
void *target_0200b360(u8 *, u8 *, s32);
void target_01ff8540(u8 *, u8 *, s32, s32);
void target_020114b0(u8 *, u8 *, u8 *, s32, u8 *, s32, s32, s32);
void target_0200f640(u8 *, s32);
void target_0200f5e0(u8 *, s32);
void target_0200f67c(u8 *, s32);
void target_0200f610(u8 *, s32);
void target_0200ef78(u8 *, u8 *);
s32 target_02039df4(void);
void target_02011960(u8 *, s32, s32);
struct Bit0_ { u8 b0 : 1; };
struct Bit7_ { u8 lo : 7; u8 b7 : 1; };
union Rec_ { struct { s32 f, adj; }; s32 w[2]; };
void target_0200f3b4(u8 *, s32, s32, u8 *, unsigned long long);
void target_020118bc(u8 *, s32, s32, s32);
void target_0200ea20(u8 *, s32);
void target_02010eb0(u8 *, u8 *);
void target_02012198(u8 *, s32, s32, s32, s32);
void target_0203ac8c(u8 *, s32, s32, s32, s32);
s32 target_0200c3cc(u8 *, s32);
void target_021e2b20(u8 *, u8 *, s32);
void target_0200d75c(u8 *, s32, s32, s32, s32, s32);
void target_0200d730(u8 *, s32, s32);
void target_01ff82f0(u8 *, s32, s32);
void target_021dfd6c(u8 *);

extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021e63a4[];
extern u8 target_021a0a6c[];
extern u8 target_021e63b0[];
extern u8 target_021e63c0[];
extern u8 target_021e63d0[];
extern u8 target_021e63e0[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021e63f0[];
extern u8 target_021a0b20[];
extern u8 target_021e6400[];
extern u8 target_021a0b48[];
extern u8 target_021e6410[];
extern u8 target_021e6420[];
extern u8 target_021e6434[];
extern u8 target_021e6448[];
extern u8 target_021e6458[];
extern u8 target_021e6468[];
extern u8 target_021e6474[];
extern u8 target_021e6488[];
extern u8 target_021e649c[];
extern u8 target_021e64b0[];
extern u8 target_021e5da4[];
extern u8 target_021e6064[];
extern u8 target_021e5c64[];
extern u8 target_021e5b64[];
extern u8 target_021e39c8[];
extern u8 target_021e3e48[];
extern u8 target_021e46c8[];
extern u8 target_021e37c8[];
extern Rec_ target_020bfc00;
extern s32 target_021a2c34;
struct G5540_ { u8 pad[0x178]; Rec_ rec; };
extern G5540_ target_021e5540;
extern s32 target_021a2bec;
struct G2d24_ { u8 pad[0x6b6]; u8 f6b6, f6b7, f6b8; };
extern G2d24_ target_021a2d24;
}

#define W(o) (*(s32 *)(a + (o)))
struct Base0_{u8 b[0x38];};struct Base1_{u8 c;};struct Derived_:Base0_,Base1_{};
#define P38(a) ((u8 *)static_cast<Base1_ *>((Derived_ *)(a)))

extern "C" void ov008_021df038_usa_Function(u8 *a)
{
    target_021dfc30(a);
    target_02035678(a);
    target_0200c2e0(target_021a2760, 3);
    target_0200c2e0(target_021a2760, 4);
    target_02003b50(target_020c94f4);
    *(s32 *)(target_020c94f4 + 0x10) = 0x11;
    *(s32 *)(target_020c94f4 + 0x138) = 0x17;
    *(s32 *)(target_020c94f4 + 0x14c) = 1;
    *(s32 *)(target_020c94f4 + 0x158) = 1;
    *(s32 *)(target_020c94f4 + 0x170) = 1;
    *(s32 *)(target_020c94f4 + 0x18c) = 2;
    *(s32 *)(target_020c94f4 + 0x190) = 1;
    *(s32 *)(target_020c94f4 + 0x194) = 0;
    target_02003e9c(target_020c94f4);
    target_0200136c(target_021e63a4);
    target_02007f08(target_021a0a6c, 0x34, target_021e63b0, 0);
    target_02007f08(target_021a0a6c, 0x38, target_021e63c0, 0);
    target_020088e0(0x34, target_021e63d0, 0, 1);
    target_0200aff0(0x30, target_021e63e0, 0, 1);
    target_02009b20(target_021a0ad0);
    target_02008d08(target_021a0b34, 3);
    target_02009b8c(target_021a0ad0);
    target_02009380(target_021a0ad0, target_021e63f0, 0, 0);
    target_02009380(target_021a0b20, target_021e6400, 0, 0);
    target_02009380(target_021a0b48, target_021e6410, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_02009380(a + 0x225f0, target_021e6420, 0, 0);
    target_02009380(a + 0x22640, target_021e6434, 0, 0);
    if (W(0x224c8) != 0) {
        target_0200274c((void *)W(0x224c8));
        W(0x224c8) = 0;
    }
    if (W(0x224cc) != 0) {
        target_0200274c((void *)W(0x224cc));
        W(0x224cc) = 0;
    }
    W(0x224c8) = (s32)target_0200b288(a + 0x224d0, target_021e6448, 1);
    W(0x224cc) = (s32)target_0200b360(a + 0x224d4, target_021e6458, 1);
    target_0200136c(target_021e6468);
    target_01ff8540(a + 0x22528, target_021e6474, 0, 0);
    target_02009380(a + 0x22604, target_021e6488, 0, 0);
    target_02009380(a + 0x22618, target_021e649c, 0, 0);
    target_02009380(a + 0x2262c, target_021e64b0, 0, 0);

    target_020114b0(a + 0x2266c, a + 0x22744, target_021e5da4, 0xb, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x24a9c, a + 0x237ec, target_021e6064, 0xd, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x252a4, a + 0x24b74, target_021e5c64, 5, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x2593c, a + 0x2537c, target_021e5b64, 4, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x273f4, a + 0x25a14, target_021e39c8, 0x12, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x2a5ac, a + 0x274cc, target_021e3e48, 0x22, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x2eb84, a + 0x2a684, target_021e46c8, 0x30, P38(a), W(0x224d0), W(0x224d4), 0);
    target_020114b0(a + 0x2f7dc, a + 0x2ec5c, target_021e37c8, 8, P38(a), W(0x224d0), W(0x224d4), 0);

    target_0200f640(a + 0x237ec, 0x20);
    target_0200f5e0(a + 0x2395c, 0x30);
    target_0200f67c(a + 0x23acc, 0x30);
    target_0200f5e0(a + 0x23c3c, 0x30);
    target_0200f5e0(a + 0x23dac, 0x30);
    target_0200f610(a + 0x23f1c, 0x20);
    target_0200f610(a + 0x2408c, 0x20);
    target_0200f610(a + 0x241fc, 0x20);
    target_0200f67c(a + 0x247bc, 0x30);
    target_0200f5e0(a + 0x2492c, 0x30);

    *(u8 **)(a + 0x24af4) = P38(a);
    *(Rec_ *)(a + 0x24af8) = target_020bfc00;
    target_0200ef78(a + 0x22b94, a + 0x22744 + target_021a2c34 * 0x170);
    target_02011960(a + 0x232c4, 0, target_02039df4());
    {
        Rec_ r = target_021e5540.rec;
        r.adj -= 0x70;
        Rec_ *rp = &r;
        target_0200f3b4(a + 0x2464c, 0x48, 8, P38(a), *(unsigned long long *)rp);
    }
    target_0200ef78(a + 0x24e54, a + 0x24b74 + target_021a2bec * 0x170);
    target_020118bc(a + 0x2f8b4, W(0x224d0), W(0x224d4), 0);
    *(u16 *)(a + 0x2f8c8) = 0x80;
    *(u16 *)(a + 0x2f8ca) = 0x6c;
    *(u8 **)(a + 0x2f90c) = P38(a);
    target_0200ea20(a + 0x2f8b4, 0);
    *(u8 **)(a + 0x2fa9c) = P38(a);
    ((Bit0_ *)(a + 0x2fa65))->b0 = 1;

    target_02010eb0(a + 0x38, a + 0x2266c);
    target_02010eb0(a + 0x38, a + 0x23714);
    target_02010eb0(a + 0x38, a + 0x24a9c);
    target_02010eb0(a + 0x38, a + 0x252a4);
    target_02010eb0(a + 0x38, a + 0x2593c);
    target_02010eb0(a + 0x38, a + 0x273f4);
    target_02010eb0(a + 0x38, a + 0x2a5ac);
    target_02010eb0(a + 0x38, a + 0x2eb84);
    target_02010eb0(a + 0x38, a + 0x2f7dc);
    target_02010eb0(a + 0x38, a + 0x2f8b4);
    target_02010eb0(a + 0x38, a + 0xc84);
    target_02010eb0(a + 0x38, a + 0x2fb50);
    target_02010eb0(a + 0x38, a + 0x19c);
    target_02010eb0(a + 0x38, a + 0x2fa44);

    target_0200ea20(a + 0x2266c, 1);
    target_0200ea20(a + 0x23714, 0);
    target_0200ea20(a + 0x24a9c, 0);
    target_0200ea20(a + 0x252a4, 0);
    target_0200ea20(a + 0x2593c, 0);
    target_0200ea20(a + 0x273f4, 0);
    target_0200ea20(a + 0x2a5ac, 0);
    target_0200ea20(a + 0x2eb84, 0);
    target_0200ea20(a + 0x2f7dc, 0);
    target_02012198(a + 0x2fa44, 1, 0x10, 1, 1);
    *(Rec_ *)(a + 0x2faf8) = target_020bfc00;
    target_0203ac8c(a + 0x2fb50, 0x370, 0xc, 0x68, 0x34);
    *(u8 **)(a + 0x2fba8) = P38(a);
    target_0200ea20(a + 0x2fb50, 0);
    a[0x3b176] = 0;

    target_02011960(a + 0x22744, 1, 0);
    target_021e2b20(a, a + 0x22744, target_0200c3cc(target_021a2760, 0x30015));
    target_02011960(a + 0x22744, 0, 0);
    target_02011960(a + 0x22a24, 0, 0);
    target_02011960(a + 0x228b4, 0, 0);

    target_0200d75c(a + 0x22d28, 0, -1, 0, -0x2d, 5);
    target_0200d75c(a + 0x22d28, 0xf, -1, 0, 0, 5);
    target_0200d75c(a + 0x22e98, 0, -1, -0x50, 0, 7);
    target_0200d75c(a + 0x22e98, 0xf, -1, 0, 0, 7);
    target_0200d75c(a + 0x23008, 0, -1, 0x50, 0, 7);
    target_0200d75c(a + 0x23008, 0xf, -1, 0, 0, 7);
    target_0200d730(a + 0x23178, 0, -1);
    target_0200d730(a + 0x23178, 0x51, 0xe0);

    target_021e2b20(a, a + 0x22744, target_0200c3cc(target_021a2760, 0x30012));
    target_021e2b20(a, a + 0x22a24, target_0200c3cc(target_021a2760, 0x30013));
    target_021e2b20(a, a + 0x228b4, target_0200c3cc(target_021a2760, 0x30014));

    G2d24_ *g = (G2d24_ *)((u8 *)&target_021a2d24 + 0);
    target_02011960(a + 0x22744, g->f6b6 == 0, 0);
    target_02011960(a + 0x228b4, g->f6b7 == 0, 0);
    target_02011960(a + 0x22a24, g->f6b8 == 0, 0);
    ((Bit7_ *)(a + 0x22764))->b7 = g->f6b6 == 0;
    ((Bit7_ *)(a + 0x228d4))->b7 = g->f6b7 == 0;
    ((Bit7_ *)(a + 0x22a44))->b7 = g->f6b8 == 0;

    for (s32 i = 0; i < 4; i++)
        target_01ff82f0(a + 0x22550 + i * 0x28, 0xc, 8);
    target_021dfd6c(a);
}
