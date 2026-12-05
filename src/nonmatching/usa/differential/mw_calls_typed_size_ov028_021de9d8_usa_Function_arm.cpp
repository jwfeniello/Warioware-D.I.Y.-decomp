typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(void *, void *, void *);

extern "C" {
void target_021df180(u8 *);
void target_02035678(u8 *);
void target_0200136c(void *);
void *target_02001304(void *, s32);
void target_02089fc4(void *, void *);
void target_02003b50(void *);
void target_02003e9c(void *);
void target_02007f08(void *, s32, void *, s32);
void target_02007a58(void *, void *, s32);
void target_020088e0(s32, void *, s32, s32);
void target_0200aff0(s32, void *, s32, s32);
void target_01ff82f0(void *, s32, s32);
void target_02009b20(void *);
void target_02008d08(void *, s32);
void target_02009b8c(void *);
void target_02008c18(void *);
void target_02009380(void *, void *, s32, s32);
void target_020095d4(void *, s32);
void target_02008fac(void *, s32, void *);
void target_02008c44(void *);
s32 target_0200b288(void *, void *, s32);
s32 target_0200b360(void *, void *, s32);
void target_020085c0(s32, s32);
void target_02010eb0(void *, void *);
void target_0200d814(void *);
void target_0200d75c(void *, s32, s32, s32, s32, s32);
void target_0200d78c(void *, s32, s32, s32, s32, s32, s32);
void target_0200ee2c(void *, s32);
void target_0200e360(void *);
void target_021df664(u8 *);
void target_020114b0(void *, void *, void *, s32, void *, s32, s32, s32);
void target_020118bc(void *, s32, s32, s32);
void target_0200aa2c(void *, s32);
void target_0200ea20(void *, s32);
void target_021df880(u8 *);
void target_0200f888(void *, s32);
void target_0200f828(void *, s32);
void target_021df840(u8 *, s32);
void target_021df540(u8 *);
u32 target_01ff8024(void *);
void target_0200604c(void *, s32);
s32 target_02039dbc(void);
void target_02005b84(void *, u16);

extern u8 target_021cad24[];
extern u8 target_021dfea0[];
extern u8 target_021dfea8[];
extern u8 target_021dfebc[];
extern u8 target_020c94f4[];
extern u8 target_021dfed0[];
extern u8 target_021a0a6c[];
extern u8 target_021dfedc[];
extern u8 target_021dfee8[];
extern u8 target_021dfef4[];
extern u8 target_021dff08[];
extern u8 target_021dff18[];
extern u8 target_021dff2c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b48[];
extern u8 target_021a0af8[];
extern u8 target_021dff3c[];
extern u8 target_021dff4c[];
extern u8 target_021dff60[];
extern u8 target_021dff6c[];
extern s32 target_021dfa68[];
extern u8 target_021df99c[];
extern u8 target_021dfb20[];
extern u8 target_021dfae0[];
extern u8 target_021df95c[];
extern u8 target_01ffe200[];
extern u8 target_020ca010[];
extern u16 target_021df94c[];
}

#define W(o) (*(s32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define BASE38 ((void *)(p != 0 ? p + 0x38 : p))
#define VCALL(obj, a, b) ((*(VFn *)(*(u8 **)(obj) + 0x38))((obj), (a), (b)))

extern "C" void ov028_021de9d8_usa_Function(u8 *p)
{
    u8 buf[0x14];
    void *r;
    u8 *q;

    target_021df180(p);
    target_02035678(p);
    W(0x3244) = *(s32 *)(target_021cad24 + 0xb2c);
    target_0200136c(target_021dfea0);
    r = target_02001304(target_021dfea8, 0);
    *(void **)(p + 0x3248) = r;
    target_02089fc4(p + 0x324c, r);
    r = target_02001304(target_021dfebc, 0);
    *(void **)(p + 0x3254) = r;
    target_02089fc4(p + 0x3258, r);

    target_02003b50(target_020c94f4);
    G(0x130) = 0;
    G(0x138) = 0x14;
    G(0x6c) = 1;
    G(0x170) = 3;
    G(0x188) = 5;
    G(0x15c) = 2;
    G(0x4) = 0;
    G(0x10) = 0x1d;
    G(0x64) = 3;
    G(0x6c) = 0;
    G(0x70) = 2;
    G(0x48) = 3;
    G(0x60) = 5;
    G(0x34) = 2;
    target_02003e9c(target_020c94f4);

    target_0200136c(target_021dfed0);
    target_02007f08(target_021a0a6c, 0x34, target_021dfedc, 0);
    target_02007f08(target_021a0a6c, 0x38, target_021dfee8, 0);
    target_02007a58(p + 0x2514, target_021dfef4, 0);
    target_020088e0(0x34, target_021dff08, 0, 1);
    target_020088e0(0x36, target_021dff18, 0, 1);
    target_0200aff0(0x30, target_021dff2c, 0, 1);
    target_01ff82f0(p + 0x24d8, 0x18, 0x10);
    H(0x24ec) = 0;
    target_02009b20(target_021a0ad0);
    target_02008d08(target_021a0b48, 2);
    target_02008d08(target_021a0af8, 2);
    target_02009b8c(target_021a0ad0);
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;

    target_02008c18(buf);
    target_02009380(buf, target_021dff3c, 0, 0);
    target_020095d4(buf, 3);
    target_02008fac(target_021a0b48, 0, buf);
    target_02008fac(target_021a0af8, 0, buf);
    target_02009380(p + 0x2500, target_021dff4c, 0, 0);
    target_02008c44(buf);

    W(0x24c8) = target_0200b288(p + 0x24d0, target_021dff60, 0);
    W(0x24cc) = target_0200b360(p + 0x24d4, target_021dff6c, 0);

    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x24, 0);
    target_020085c0(0x25, 0);
    target_020085c0(0x26, 0);
    target_020085c0(0x27, 0);

    *(void **)(p + 0x2f20) = BASE38;
    target_02010eb0(p + 0x2ec8, p + 0x2fa0);
    target_02010eb0(p + 0x2ec8, p + 0x307c);
    target_0200d814(p + 0x2eec);
    target_0200d75c(p + 0x2eec, 0, -1, 0, 0, 1);
    target_0200d75c(p + 0x2eec, 0xc, -1, 0, 0xc0, 0);
    target_0200ee2c(p + 0x2ec8, 0);
    target_0200e360(p + 0x2ec8);

    W(0x2f24) = target_021dfa68[0x18 / 4];
    W(0x2f28) = target_021dfa68[0x1c / 4] - 0x70;
    W(0x2f7c) = target_021dfa68[0x28 / 4];
    W(0x2f80) = target_021dfa68[0x2c / 4] - 0x70;
    W(0x2f74) = target_021dfa68[0x38 / 4];
    W(0x2f78) = target_021dfa68[0x3c / 4] - 0x70;

    target_021df664(p);
    target_020114b0(p + 0x2520, p + 0x25f8, target_021df99c, 1, BASE38, W(0x24d0), W(0x24d4), 0);
    *(void **)(p + 0x2578) = BASE38;
    q = p + 0x2520;
    target_0200d814(q + 0x24);
    target_0200d78c(q + 0x24, 0, -1, 0, 0, 0, 0);
    target_0200d78c(q + 0x24, 8, -1, 0, 0, 0, 1);
    target_02010eb0(p + 0x2ec8, p + 0x2520);
    target_020118bc(p + 0x2d58, W(0x24d0), W(0x24d4), 0);
    H(0x2ec4) = 0x28;
    target_0200aa2c(p + 0x2e20, 0x11);
    H(0x2ebc) &= ~0xc00;
    H(0x2d6c) = 0xf4;
    H(0x2d6e) = 0xc;
    target_0200ea20(p + 0x2d58, 0);
    target_021df880(p);

    target_020114b0(p + 0x2768, p + 0x2840, target_021dfb20, 2, BASE38, W(0x24d0), W(0x24d4), 0);
    *(void **)(p + 0x27c0) = BASE38;
    target_0200f888(p + 0x2840, 0x30);
    target_0200f828(p + 0x29b0, 0x30);
    target_021df840(p, 0);
    VCALL(p + 0x2b20, target_021dfae0, BASE38);

    W(0x2b7c) = target_021dfa68[0x30 / 4];
    W(0x2b80) = target_021dfa68[0x34 / 4] - 0x70;
    target_0200d814(p + 0x2b44);
    target_0200d78c(p + 0x2b44, 0, -1, 0, 0, 0, 0);
    target_0200d78c(p + 0x2b44, 8, -1, 0, 0, 0, 1);
    target_020118bc(p + 0x2be8, W(0x24d0), W(0x24d4), 0);
    VCALL(p + 0x2be8, target_021df95c, BASE38);

    target_02010eb0(p + 0x38, p + 0x2ec8);
    target_02010eb0(p + 0x38, p + 0x2b20);
    target_02010eb0(p + 0x38, p + 0x2768);
    target_02010eb0(p + 0x38, p + 0x2be8);
    target_02010eb0(p + 0x38, p + 0x2d58);
    target_02010eb0(p + 0x38, p + 0x3158);

    *(void **)(p + 0x31b0) = BASE38;
    p[0x3179] = (p[0x3179] & ~1) | 1;
    target_021df540(p);
    W(0x3260) = target_01ff8024(target_01ffe200) & 3;
    target_0200604c(target_020ca010, 0x3c);
    if (target_02039dbc() != 0)
        target_02005b84(p + 0x3264, target_021df94c[W(0x3260)]);
}
