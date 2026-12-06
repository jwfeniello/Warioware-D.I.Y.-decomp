/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov018). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" void target_021eeb3c(...);
extern "C" void target_02035678(...);
extern "C" void target_0200c2e0(...);
extern "C" s32 target_0200c3cc(...);
extern "C" void target_02003b50(...);
extern "C" void target_02003e9c(...);
extern "C" void target_02008ddc(...);
extern "C" void target_0200136c(...);
extern "C" s32 target_02007eb0(...);
extern "C" void target_02007a58(...);
extern "C" void target_020088e0(...);
extern "C" void target_0200aff0(...);
extern "C" void target_02009b20(...);
extern "C" void target_02008e20(...);
extern "C" s32 target_021f7928(...);
extern "C" void target_02009380(...);
extern "C" s32 target_0200b288(...);
extern "C" s32 target_0200b360(...);
extern "C" void target_01ff8540(...);
extern "C" void target_020085c0(...);
extern "C" void target_021de834(...);
extern "C" void target_020114b0(...);
extern "C" s32 target_02010eb0(...);
extern "C" s32 target_02046d6c(...);
extern "C" void target_02039d9c(...);
extern "C" void target_02045e50(...);
extern "C" void target_020118bc(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02046ca8(...);
extern "C" void target_021f3560(...);
extern "C" s32 target_021f78a0(...);
extern "C" s32 target_020b3f68(...);
extern "C" void target_02011960(...);
extern "C" void target_0203753c(...);
extern "C" s32 target_021f78e4(...);
extern "C" s32 target_021f7a04(...);
extern "C" void target_0200aa2c(...);
extern "C" s32 target_021ed3c8(...);
extern "C" s32 target_021f7958(...);
extern "C" void target_021f4510(...);
extern "C" void target_021f3af0(...);
extern "C" s32 target_021f79a0(...);
extern "C" void target_02038e58(...);
extern "C" void target_02039814(...);
extern "C" void target_0203984c(...);
extern "C" void target_02039934(...);
extern "C" void target_021f7338(...);
extern "C" void target_0200604c(...);
extern "C" void target_02012198(...);

extern "C" u8 target_021a2760[];
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_0220c2dc[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_0220c2e8[];
extern "C" u8 target_0220c2f4[];
extern "C" u8 target_0220c300[];
extern "C" u8 target_0220c30c[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_0220c318[];
extern "C" u8 target_0220c324[];
extern "C" u8 target_0220c330[];
extern "C" u8 target_0220c33c[];
extern "C" u8 target_0220c34c[];
extern "C" u8 target_0220c35c[];
extern "C" u8 target_0220c36c[];
extern "C" u8 target_0220c37c[];
extern "C" u8 target_0220c388[];
extern "C" u8 target_0220c394[];
extern "C" u8 target_0220c3a0[];
extern "C" u8 target_0220c3b4[];
extern "C" u8 target_0220c3c8[];
extern "C" u8 target_0220a244[];
extern "C" u8 *target_021a2c1c;
extern "C" u8 target_0220ad1c[];
extern "C" u8 target_0220a8a4[];
extern "C" u8 target_0220a69c[];
extern "C" u8 target_0220a964[];
extern "C" u8 target_0220a71c[];
extern "C" u8 target_0220a79c[];
extern "C" u8 target_021ff1ac[];
extern "C" u8 target_0220b5dc[];
extern "C" u8 target_0220ac1c[];
extern "C" u8 target_021ff5ac[];
extern "C" u8 target_021ff02c[];
extern "C" u8 target_0220b29c[];
extern "C" u8 target_0220ae9c[];
extern "C" u8 target_0220b09c[];
extern "C" u8 target_021fefec[];
extern "C" u8 *target_021a2c20;
extern "C" u8 target_021a2b6b;
extern "C" u8 target_021a2b75;
extern "C" s32 target_021a2bfc;
extern "C" s32 target_021a2c24;
extern "C" u8 target_020bfc00[];
extern "C" u8 target_020ca010[];

struct V2 { s32 w[2]; };
struct Gadget {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13();
    virtual void Attach(void *, u8 *);
};
struct Head { u8 pad[0x38]; };
struct Part { u8 data[4]; };
struct Scene : Head, Part {};
#pragma always_inline on

#define P(o) (s + (o))
#define W(o) (*(s32 *)(s + (o)))
#define H(o) (*(u16 *)(s + (o)))
#define B(o) (*(u8 *)(s + (o)))
#define GW(g, o) (*(s32 *)((g) + (o)))
#define SUB38 ((u8 *)static_cast<Part *>((Scene *)s))
#define RES0 W(0x24d0)
#define RES1 W(0x24d4)
#define LOAD_ANIM(a, b, c, d) target_020114b0(P(a), P(b), c, d, SUB38, RES0, RES1, 0)
#define VCALL(obj, off) (*(VFn *)(*(u8 **)(obj) + (off)))
#define LOAD_PAL(id, name) target_02007a58(target_021a0a6c + target_02007eb0(id) * 0xc, name, 0)
#define NO_EXTRA_FLAGS (target_021a2b6b == 0 && target_021a2b75 == 0 && B(0x1c9e4) == 0)
#define SLOT(n) (((u8 (*)[0x170])P(0xe66c))[n])

extern "C" void ov018_021ed9a0_usa_Function(u8 *s)
{
    u8 *g;
    s32 i;
    s32 n;
    s32 r;
    s32 v;

    target_021eeb3c(s);
    target_02035678(s);
    target_0200c2e0(target_021a2760, 0x16);
    target_0200c2e0(target_021a2760, 0x17);
    target_0200c2e0(target_021a2760, 0x13);
    target_02003b50(target_020c94f4);
    g = target_020c94f4;
    GW(g, 0x130) = 0;
    GW(g, 0x158) = 3;
    GW(g, 0x170) = 3;
    GW(g, 0x188) = 1;
    GW(g, 0x18c) = 0;
    GW(g, 0x174) = 1;
    GW(g, 0x198) = 2;
    GW(g, 0x10) = 0x17;
    GW(g, 0x138) = 0x1f;
    target_02003e9c(target_020c94f4);
    target_02008ddc(target_021a0af8, 1, 0);
    target_0200136c(target_0220c2dc);
    LOAD_PAL(0x14, target_0220c2e8);
    LOAD_PAL(0x24, target_0220c2e8);
    LOAD_PAL(0x18, target_0220c2f4);
    LOAD_PAL(0x28, target_0220c2f4);
    target_020088e0(0x14, target_0220c300, 0, 1);
    target_020088e0(0x24, target_0220c300, 0, 1);
    target_0200aff0(0x10, target_0220c30c, 0, 1);
    target_0200aff0(0x20, target_0220c30c, 0, 1);
    target_02009b20(target_021a0ad0);
    target_02008ddc(target_021a0b5c, 3, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02008e20(target_021a0b5c, 0);
    if (target_021f7928(s) != 0) {
        target_02009380(target_021a0ad0, target_0220c318, 0, 0);
    } else {
        target_02009380(target_021a0ad0, target_0220c324, 0, 0);
    }
    target_02009380(target_021a0b20, target_0220c330, 0, 0);
    target_02009380(target_021a0b5c, target_0220c33c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x9c] = 1;
    target_02009380(P(0x2528), target_0220c33c, 0, 0);
    target_02009380(P(0x253c), target_0220c34c, 0, 0);
    target_02009380(P(0x2550), target_0220c35c, 0, 0);
    target_02009380(P(0x2564), target_0220c36c, 0, 0);
    W(0x24c8) = target_0200b288(P(0x24d0), target_0220c37c, 1);
    W(0x24cc) = target_0200b360(P(0x24d4), target_0220c388, 1);
    target_0200136c(target_0220c394);
    target_01ff8540(P(0x24d8), target_0220c3a0, 0, 0);
    target_02009380(P(0x2500), target_0220c3b4, 0, 0);
    target_02009380(P(0x2514), target_0220c3c8, 0, 0);
    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x24, 0);
    target_020085c0(0x25, 0);
    target_020085c0(0x26, 0);
    target_020085c0(0x27, 0);
    target_021de834(P(0x25a8), RES0, RES1, 0, 0x29);
    *(u8 **)P(0x2600) = SUB38;
    g = target_0220a244;
    {
        V2 a, b;
        a.w[0] = GW(g, 0x290);
        a.w[1] = GW(g, 0x294) - 0x70;
        *(V2 *)P(0xa824) = a;
        b.w[0] = GW(g, 0x288);
        b.w[1] = GW(g, 0x28c) - 0x70;
        *(V2 *)P(0xa82c) = b;
    }
    *(u8 **)P(0xa810) = target_021a2c1c;
    W(0xa814) = 0;
    W(0xa818) = 0;

    LOAD_ANIM(0xaecc, 0xafa4, target_0220ad1c, 6);
    LOAD_ANIM(0xb844, 0xb91c, target_0220a8a4, 3);
    LOAD_ANIM(0xbd6c, 0xbe44, target_0220a69c, 2);
    LOAD_ANIM(0xc124, 0xc1fc, target_0220a964, 3);
    LOAD_ANIM(0xc64c, 0xc724, target_0220a71c, 2);
    LOAD_ANIM(0xca04, 0xcadc, target_0220a79c, 2);
    LOAD_ANIM(0xcdbc, 0xce94, target_021ff1ac, 0x10);
    LOAD_ANIM(0xe594, 0xe66c, target_0220b5dc, 0x34);
    LOAD_ANIM(0xa834, 0xa90c, target_0220ac1c, 4);
    LOAD_ANIM(0x1312c, 0x13204, target_021ff5ac, 0x3b);
    LOAD_ANIM(0x186d4, 0x187ac, target_021ff02c, 6);
    LOAD_ANIM(0x1904c, 0x19124, target_0220b29c, 0xd);
    LOAD_ANIM(0x1a3d4, 0x1a4ac, target_0220ae9c, 8);
    LOAD_ANIM(0x1b02c, 0x1b104, target_0220b09c, 8);

    target_02010eb0(P(0x38), P(0xaecc));
    target_02010eb0(P(0x38), P(0xb844));
    target_02010eb0(P(0x38), P(0xbd6c));
    target_02010eb0(P(0x38), P(0xc64c));
    target_02010eb0(P(0x38), P(0xcdbc));
    target_02010eb0(P(0x38), P(0x186d4));
    target_02010eb0(P(0x38), P(0xe594));
    target_02010eb0(P(0x38), P(0xca04));
    target_02010eb0(P(0x38), P(0x1312c));
    target_02010eb0(P(0x38), P(0xc124));
    target_02010eb0(P(0x38), P(0xc84));
    target_02010eb0(P(0x38), P(0x19c));
    target_02010eb0(P(0x38), P(0xa834));
    target_02010eb0(P(0x38), P(0x1904c));
    target_02010eb0(P(0x38), P(0x1a3d4));
    target_02010eb0(P(0x38), P(0x1b02c));
    target_02010eb0(P(0x38), P(0x25a8));
    target_02010eb0(P(0x38), P(0x1bd60));
    target_02010eb0(P(0x38), P(0xedc));
    target_02010eb0(P(0x38), P(0x1bed0));
    target_02010eb0(P(0x38), P(0x1bc84));
    target_02010eb0(P(0x38), P(0x1c2c0));

    if (target_02046d6c(P(0x1c2c0)) != 0) {
        target_02039d9c(s);
        target_02045e50(P(0x1bed0));
        *(u8 **)P(0x1bf28) = SUB38;
        target_020118bc(P(0x1bd60), RES0, RES1, 0);
        ((Gadget *)P(0x1bd60))->Attach(target_021fefec, SUB38);
        target_0200ea20(P(0x1bd60), 0);
        B(0x1bd78) = 1;
        target_02046ca8(P(0x1c2c0), RES0, RES1, 0, 0);
        *(u8 **)P(0x1c318) = SUB38;
        *(u8 **)P(0x1c3d8) = P(0x1bc84);
        *(u8 **)P(0x1c3dc) = P(0xedc);
        *(u8 **)P(0x1c3e0) = P(0x1bd60);
        *(u8 **)P(0x1c3e4) = P(0x1bed0);
        *(u8 **)P(0x1c3d4) = P(0x19c);
        *(u8 **)P(0x1c3d0) = P(0x2500);
        H(0x1c398) = 0x220;
    }
    *(u8 **)P(0x1bcdc) = SUB38;
    B(0x1bca5) = (u8)((B(0x1bca5) & ~1) | 1);
    target_021f3560(s);

    n = target_021f78a0(s);
    if (n == 0) {
        v = 0xab;
    } else if ((u32)n < 6) {
        v = target_020b3f68(n * 0x24, 6) + 0xab;
    } else {
        v = target_020b3f68((n - 6) * 0x24, 0xc) + 0xcf;
    }
    H(0xb6e8) = (u16)v;
    target_02011960(P(0xd454), 0, n);
    g = target_021a2c20;
    g[0x34] = 0;
    target_0203753c(P(0xd004), g + 0x1c);

    if (target_021f78e4(s) != 0) {
        target_0200ea20(P(0xda14), 0);
        target_0200ea20(P(0xdb84), 1);
        if (target_021f7a04(s) == 0) {
            target_02011960(P(0xb114), 0, 5);
        } else {
            target_02011960(P(0xb114), 0, 2);
        }
        if (!NO_EXTRA_FLAGS) {
            target_0200aa2c(P(0xdc4c), 0x92);
        } else {
            target_0200aa2c(P(0xdc4c), 0x91);
        }
    } else {
        target_0200ea20(P(0xda14), 1);
        target_0200ea20(P(0xdb84), 0);
        if (target_021f7a04(s) == 0) {
            target_02011960(P(0xb114), 0, 4);
        }
        H(0xd5d8) = 0xa2;
        H(0xd5da) = H(0xd5d8) - 0xb7;
        if (!NO_EXTRA_FLAGS) {
            target_0200aa2c(P(0xdadc), 0x8f);
        }
    }
    if (target_021a2b75 != 0) {
        target_0200aa2c(P(0xddbc), 0xb0);
    }
    if (target_021ed3c8(target_021a2c1c, target_021a2bfc) != 0) {
        target_0200ea20(P(0xb844), 1);
        target_0200ea20(P(0xbd6c), 0);
    } else {
        target_0200ea20(P(0xb844), 0);
        target_0200ea20(P(0xbd6c), 1);
    }
    if (target_021f7958(s) != 0) {
        target_0200ea20(P(0xb91c), 1);
    } else {
        target_0200ea20(P(0xb91c), 0);
    }
    target_0200ea20(P(0xc64c), 0);
    target_0200ea20(P(0xc124), 0);
    target_02011960(P(0xd2e4), 0, target_021a2c24);

    if (target_021a2c24 == 1 || target_021f7928(s) != 0) {
        for (i = 0; i < target_021a2c1c[6]; i++) {
            if (target_021ed3c8(*(u8 *volatile *)&target_021a2c1c, i) == 0) {
                u8 *e = s + i * 0x170 + 0x10000;
                *(V2 *)(e + 0xac8) = *(V2 *)target_020bfc00;
                target_0200aa2c(SLOT(i + 0x19) + 0xc8, 0x151);
            }
        }
        target_0200ea20(P(0xca04), 0);
    }
    if (target_021f7928(s) == 0) {
        target_021f4510(s);
    } else {
        for (i = 0; i < target_021a2c1c[6]; i++) {
            u16 *h = (u16 *)(SLOT(i + 0x19) + 0x164);
            *h = (u16)(*h & ~0xf000);
        }
    }
    target_021f3af0(s);
    target_0200ea20(P(0x12fbc), 0);
    for (i = target_021a2c1c[6]; i < 0x18; i++) {
        target_0200ea20(SLOT(i + 0x19), 0);
        target_0200ea20(SLOT(i), 0);
    }
    if (target_021f79a0(s) != 0) {
        target_0200ea20(P(0xb284), 0);
        target_0200ea20(P(0xb3f4), 0);
        target_0200ea20(P(0xb564), 0);
        target_0200ea20(P(0xb6d4), 0);
        target_0200ea20(P(0xd454), 0);
        target_0200ea20(P(0x186d4), 0);
    }
    target_02038e58(s, 0, 0, 1);
    if (target_021f7928(s) == 0 && target_021a2c24 != 3) {
        r = target_0200c3cc(target_021a2760, 0x170008);
        target_02039814(s, r);
    }
    target_0203984c(s);
    target_02039934(s);
    target_0200ea20(P(0x1904c), 0);
    target_0200ea20(P(0x1a3d4), 0);
    target_0200ea20(P(0x1b02c), 0);
    target_0200ea20(P(0xad5c), 0);
    target_021f7338(s);
    g = target_0220a244;
    {
        V2 c;
        c.w[0] = GW(g, 0x280);
        c.w[1] = GW(g, 0x284) - 0x70;
        *(V2 *)P(0x1bb70) = c;
    }
    B(0xcddc) &= ~0x20;
    B(0x1314c) &= ~0x20;
    B(0x186f4) &= ~0x20;
    B(0xcddc) &= ~0x10;
    B(0x1314c) &= ~0x10;
    B(0x186f4) &= ~0x10;
    target_02008e20(target_021a0b5c, 0);
    target_0200604c(target_020ca010, 0x1d);
    target_02012198(P(0x1bc84), 1, 0x10, 1, 1);
    *(V2 *)P(0x1bd38) = *(V2 *)target_020bfc00;
}
