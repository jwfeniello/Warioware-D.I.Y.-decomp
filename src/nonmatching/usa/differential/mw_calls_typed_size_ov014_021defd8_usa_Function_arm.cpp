typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 target_01ff82f0(...);
s32 target_01ff8540(...);
s32 target_0200136c(...);
s32 target_02003b50(...);
s32 target_02003e9c(...);
s32 target_02005f30(...);
s32 target_0200604c(...);
s32 target_02007f08(...);
s32 target_020085c0(...);
s32 target_020088e0(...);
s32 target_02008d08(...);
s32 target_02009380(...);
s32 target_02009b20(...);
s32 target_02009b8c(...);
s32 target_0200aa2c(...);
s32 target_0200aff0(...);
s32 target_0200b288(...);
s32 target_0200b360(...);
s32 target_0200c2e0(...);
s32 target_0200c3cc(...);
s32 target_0200e360(...);
s32 target_0200ea20(...);
s32 target_0200ee5c(...);
s32 target_0200f3b4(...);
s32 target_02010eb0(...);
s32 target_020114b0(...);
s32 target_020118bc(...);
s32 target_02011960(...);
s32 target_02011cc8(...);
s32 target_02011dbc(...);
s32 target_02011ddc(...);
s32 target_02035678(...);
s32 target_02038dd0(...);
s32 target_02038de4(...);
s32 target_02039d9c(...);
s32 target_02039dbc(...);
s32 target_0203ac8c(...);
s32 target_02045e50(...);
s32 target_02046ca8(...);
s32 target_02046d6c(...);
s32 target_021dfc24(...);
s32 target_021e18a8(...);
s32 target_021e1c78(...);
s32 target_021e1dd8(...);
s32 target_021e1f4c(...);

extern u8 target_020bfc00[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern s32 target_021a2c10;
extern s32 target_021a2c18;
extern s32 target_021a2c24;
extern s32 target_021a2c28;
extern u8 target_021cad24[];
extern u8 target_021e273c[];
extern u8 target_021e277c[];
extern u8 target_021e27bc[];
extern u8 target_021e283c[];
extern u8 target_021e2c00[];
extern u32 target_021e2c98[];
extern u8 target_021e2e9c[];
extern u8 target_021e2f1c[];
extern u8 target_021e2f9c[];
extern u8 target_021e30a4[];
extern u8 target_021e335c[];
extern u8 target_021e345c[];
extern u8 target_021e369c[];
extern u8 target_021e395c[];
extern u8 target_021e3968[];
extern u8 target_021e3974[];
extern u8 target_021e3980[];
extern u8 target_021e398c[];
extern u8 target_021e3998[];
extern u8 target_021e39a8[];
extern u8 target_021e39b4[];
extern u8 target_021e39c0[];
extern u8 target_021e39cc[];
extern u8 target_021e39e0[];
extern u8 target_021e39f4[];
}

typedef void (*VFunc2)(void *, void *, void *);
typedef void (*VFunc0)(void *);

#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
#define BASE (p != 0 ? p + 0x38 : (u8 *)0)

extern "C" void ov014_021defd8_usa_Function(u8 *p) {
    u8 *g;
    u8 *t;
    s32 i;
    s32 v;
    u8 *obj;

    target_021dfc24(p);
    target_02035678(p);
    target_0200c2e0(target_021a2760, 0x1a);
    target_0200c2e0(target_021a2760, 0x1b);
    g = target_020c94f4;
    target_02003b50(g);
    *(u32 *)(g + 0x130) = 0;
    *(u32 *)(g + 0x138) = 0x13;
    if (target_021a2c24 == 1) {
        *(u32 *)(g + 0x138) &= ~2;
    }
    *(u32 *)(g + 0x190) = 1;
    *(u32 *)(g + 0x14c) = 1;
    *(u32 *)(g + 0x158) = 4;
    *(u32 *)(g + 0x188) = 5;
    *(u32 *)(g + 0x4) = 0;
    *(u32 *)(g + 0x10) = 0x17;
    *(u32 *)(g + 0x48) = 3;
    target_02003e9c(g);
    target_0200136c(target_021e395c);
    target_02007f08(target_021a0a6c, 0x34, target_021e3968, 0);
    target_02007f08(target_021a0a6c, 0x38, target_021e3974, 0);
    target_020088e0(0x14, target_021e3980, 0, 1);
    target_020088e0(0x16, target_021e3980, 0, 1);
    target_020088e0(0x24, target_021e3980, 0, 1);
    target_020088e0(0x25, target_021e3980, 0, 1);
    target_0200aff0(0x30, target_021e398c, 0, 1);
    target_01ff82f0(p + 0x2500, 0x18, 0x10);
    H(0x2514) = 0;
    for (i = 0; i < 4; i++) {
        target_01ff82f0(p + 0x2528 + i * 0x28, 8, 8);
        H(0x253c + i * 0x28) = 0;
    }
    target_02009b20(target_021a0ad0);
    target_02008d08(target_021a0b34, 3);
    target_02009b8c(target_021a0ad0);
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x9c] = 1;
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_02009380(p + 0x25c8, target_021e3998, 0, 0);
    for (i = 0; i < 2; i++) {
        target_02009380(p + 0x25dc + i * 0x14, target_021e2c98[i], 0, 0);
    }
    W(0x24c8) = target_0200b288(p + 0x24d0, target_021e39a8, 0);
    W(0x24cc) = target_0200b360(p + 0x24d4, target_021e39b4, 0);
    target_0200136c(target_021e39c0);
    target_01ff8540(p + 0x24d8, target_021e39cc, 0, 0);
    target_02009380(p + 0x2604, target_021e39e0, 0, 0);
    target_02009380(p + 0x2618, target_021e39f4, 0, 0);
    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x24, 0);
    target_020085c0(0x25, 0);
    target_020085c0(0x26, 0);
    target_020085c0(0x27, 0);
    target_020085c0(0x27, 1);

    target_020114b0(p + 0x5f54, p + 0x602c, target_021e283c, 4, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x5fac) = (u32)BASE;
    target_02011960(p + 0x647c, 0, target_021a2c24);
    v = target_021a2c24;
    if (v == 0 || v == 4) {
        target_02011960(p + 0x630c, 0, *(u32 *)(target_021cad24 + 0xb38));
    } else {
        target_02011960(p + 0x630c, 0, 2);
    }
    target_020114b0(p + 0x65ec, p + 0x66c4, target_021e273c, 1, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x6644) = (u32)BASE;
    t = target_021e2c00;
    target_0200f3b4(p + 0x66c4, 0x48, 8, BASE, *(u32 *)(t + 0x188), *(s32 *)(t + 0x18c) - 0x70);
    target_0200aa2c(p + 0x678c, (s16)(target_021a2c18 + 0x4b));
    target_02011ddc(p + 0x262c, p + 0x2714, target_021e27bc, 2, BASE, W(0x24d0), W(0x24d4), 0);
    target_020114b0(p + 0x29fc, p + 0x2ad4, target_021e335c, 4, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x2a54) = (u32)BASE;
    target_020114b0(p + 0x3094, p + 0x316c, target_021e2e9c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x30ec) = (u32)BASE;
    target_020114b0(p + 0x344c, p + 0x3524, target_021e30a4, 3, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x34a4) = (u32)BASE;
    target_020114b0(p + 0x3974, p + 0x3a4c, target_021e2f1c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x39cc) = (u32)BASE;
    target_020114b0(p + 0x3d2c, p + 0x3e04, target_021e345c, 9, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x3d84) = (u32)BASE;
    target_020114b0(p + 0x4af4, p + 0x4bcc, target_021e2f9c, 2, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x4b4c) = (u32)BASE;
    target_020114b0(p + 0x4eac, p + 0x4f84, target_021e369c, 0xb, BASE, W(0x24d0), W(0x24d4), 0);
    W(0x4f04) = (u32)BASE;
    B(0x5bc0) = 0;
    target_02010eb0(p + 0x38, p + 0x262c);
    target_02010eb0(p + 0x38, p + 0x29fc);
    target_02010eb0(p + 0x38, p + 0x3094);
    target_02010eb0(p + 0x38, p + 0x344c);
    target_02010eb0(p + 0x38, p + 0x3974);
    target_02010eb0(p + 0x38, p + 0x3d2c);
    target_02010eb0(p + 0x38, p + 0x4af4);
    target_02010eb0(p + 0x38, p + 0x4eac);
    target_02010eb0(p + 0x38, p + 0x65ec);
    target_02010eb0(p + 0x38, p + 0x5f54);
    target_02010eb0(p + 0x38, p + 0x6834);
    target_02010eb0(p + 0x38, p + 0xc84);
    target_02010eb0(p + 0x38, p + 0x7318);
    target_02010eb0(p + 0x38, p + 0x19c);
    target_02010eb0(p + 0x38, p + 0x6aa0);
    target_02010eb0(p + 0x38, p + 0xedc);
    target_02010eb0(p + 0x38, p + 0x6c10);
    target_02010eb0(p + 0x38, p + 0x69c4);
    target_02010eb0(p + 0x38, p + 0x7000);

    if (target_02046d6c(p + 0x7000)) {
        target_02039d9c(p);
        target_02045e50(p + 0x6c10);
        W(0x6c68) = (u32)BASE;
        target_020118bc(p + 0x6aa0, W(0x24d0), W(0x24d4), 0);
        obj = p + 0x6aa0;
        ((VFunc2)(*(u32 *)(*(u32 *)obj + 0x38)))(obj, target_021e277c, BASE);
        target_0200ea20(p + 0x6aa0, 0);
        B(0x6ab8) = 1;
        target_02046ca8(p + 0x7000, W(0x24d0), W(0x24d4), 0, 0x53);
        W(0x7058) = (u32)BASE;
        W(0x7118) = (u32)(p + 0x69c4);
        W(0x711c) = (u32)(p + 0xedc);
        W(0x7120) = (u32)(p + 0x6aa0);
        W(0x7124) = (u32)(p + 0x6c10);
        W(0x7114) = (u32)(p + 0x19c);
        W(0x7110) = (u32)(p + 0x2604);
        H(0x70d8) = 0x280;
    }
    target_02038de4(p, target_0200c3cc(target_021a2760, 0x1b0001));
    B(0x2334) = 1;
    W(0x7370) = (u32)BASE;
    target_0203ac8c(p + 0x7318, 0x370, 9, 0x68, 0x34);
    B(0x1293e) = 0;
    H(0x12942) = 2;
    target_0200aa2c(p + 0x12180, 2);
    target_0200ea20(p + 0x7318, 0);
    target_0200ea20(p + 0xc84, 0);
    target_020118bc(p + 0x6834, W(0x24d0), W(0x24d4), 0);
    H(0x6848) = 0x80;
    H(0x684a) = 0x6c;
    W(0x688c) = (u32)BASE;
    target_0200ea20(p + 0x6834, 0);
    W(0x6a1c) = (u32)BASE;
    B(0x69e5) = (B(0x69e5) & ~1) | 1;
    target_02011dbc(p + 0x262c, BASE, *(u32 *)(t + 0x180), *(s32 *)(t + 0x184) - 0x70);
    target_02011cc8(p + 0x262c, (s16)target_021a2c10);
    target_021e1dd8(p);
    target_021e1f4c(p);
    target_021e1c78(p, target_021a2c28);
    target_021e18a8(p);
    if (target_021a2c24 == 3) {
        ((VFunc0)(*(u32 *)(*(u32 *)p + 0x40)))(p);
        target_02038dd0(p);
        target_0200ee5c(p + 0x66c4, 0, ((u32 *)target_020bfc00)[0], ((u32 *)target_020bfc00)[1]);
        target_0200e360(p + 0x66c4);
    }
    target_0200604c(target_020ca010, 0x18);
    if (target_02039dbc()) {
        target_02005f30(target_020ca010, 0x163);
    }
}
