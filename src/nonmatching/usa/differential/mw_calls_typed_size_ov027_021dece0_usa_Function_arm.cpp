typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

struct BgSetup {
    u8 pad[0x14];
    void (**vt)(BgSetup *, int);
};

struct Slot {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(int);
};

extern "C" {
void target_021df880(u8 *);
void target_02035678(u8 *);
void target_02003b50(u8 *);
void target_02003e9c(u8 *);
void target_0200136c(u8 *);
int target_02007eb0(int);
void target_02007a58(u8 *, u8 *, int);
void target_020088e0(int, u8 *, int, int);
void target_0200aff0(int, u8 *, int, int);
void target_02009b20(u8 *);
void target_02008ddc(u8 *, int, int);
void target_02008e20(u8 *, int);
void target_02009380(u8 *, u8 *, int, int);
u32 target_0200b288(u8 *, u8 *, int);
u32 target_0200b360(u8 *, u8 *, int);
void target_020085c0(int, int);
void target_020114b0(u8 *, u8 *, u8 *, int, u8 *, u32, u32, int);
void target_02010eb0(u8 *, u8 *);
void target_0203753c(u8 *, u8 *, int);
int target_0200aa84(u8 *);
void target_0208b0c4(void *, u32, int, int, int);
void target_0203734c(void *, void *, u8 *, int, int);
void target_020175e4(void *, int, int, int, int, void *);
void target_02011960(u8 *, int, int);
void target_02042e48(void *, u8 *, int);
void target_0200ea20(u8 *, int);
int target_02008ac0(int);
void target_0208b098(void *, int, int, int, int);
int target_02009d54(int);
void target_0208b14c(int, int, int, int, int, int, int, int);
void target_0202d44c(s8 *, void *);
void target_020346e8(u8 *, int);
void target_0200aa2c(u8 *, s16);
void target_021e1204(u8 *);
void target_021e1310(u8 *);
void target_0200ac00(u8 *);
void target_0200a90c(u8 *);
int target_020263a8(void);
void *target_020263b8(void);
int target_0202645c(void *);
void target_02012198(u8 *, int, int, int, int);

extern u8 target_020c94f4[];
extern u8 target_021e3be8[];
extern u8 target_021a0a6c[];
extern u8 target_021e3bf4[];
extern u8 target_021e3c00[];
extern u8 target_021e3c0c[];
extern u8 target_021e3c1c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021e3c2c[];
extern u8 target_021e3c3c[];
extern u8 target_021e3c4c[];
extern u8 target_021e3c58[];
extern u8 target_021e23a8[];
extern u8 target_021e3368[];
extern u8 target_021e2d68[];
extern u8 target_021e26e8[];
extern u8 target_021e2828[];
extern u8 target_021e2968[];
extern u8 target_021e14b4[];
extern u8 target_021e16f4[];
extern u8 target_021e1534[];
extern u8 *target_021cb850;
extern u8 target_021a0a38[];
extern u8 target_021a0a30[];
extern u32 target_020bfc00[];
extern u8 target_0219f010[];
}

#define W(o) (*(u32 *)(g + (o)))
#define S32(o) (*(s32 *)(a + (o)))
#define U32(o) (*(u32 *)(a + (o)))

static inline u8 *Sub(u8 *a) { return a ? a + 0x38 : a; }

extern "C" void ov027_021dece0_usa_Function(u8 *a)
{
    struct {
        u8 buf10[0x10];
        u8 buf20[0x18];
        u8 buf38[0x10];
        BgSetup buf48;
        u8 buf60[0x10];
        BgSetup buf70;
        u8 str88[0x4c];
        u8 strd4[0x100];
    } f;
    u8 *g;
    int i;
    u8 **gp = &target_021cb850;

    target_021df880(a);
    target_02035678(a);
    target_02003b50(target_020c94f4);
    g = target_020c94f4;
    W(0x130) = 0;
    W(0x188) = 1;
    W(0x14c) = 0;
    W(0x158) = 4;
    W(0x190) = 1;
    W(0x64) = 1;
    W(0x10) = 0x13;
    W(0x138) = 0x11;
    target_02003e9c(target_020c94f4);
    target_0200136c(target_021e3be8);
    target_02007a58(target_021a0a6c + target_02007eb0(0x14) * 0xc, target_021e3bf4, 0);
    target_02007a58(target_021a0a6c + target_02007eb0(0x24) * 0xc, target_021e3bf4, 0);
    target_02007a58(target_021a0a6c + target_02007eb0(0x18) * 0xc, target_021e3c00, 0);
    target_02007a58(target_021a0a6c + target_02007eb0(0x28) * 0xc, target_021e3c00, 0);
    target_020088e0(0x14, target_021e3c0c, 0, 1);
    target_020088e0(0x24, target_021e3c0c, 0, 1);
    target_0200aff0(0x10, target_021e3c1c, 0, 1);
    target_0200aff0(0x20, target_021e3c1c, 0, 1);
    target_02009b20(target_021a0ad0);
    target_02008ddc(target_021a0b34, 1, 0);
    for (i = 0; i < 8; i++)
        target_021a0ad0[0x10 + i * 0x14] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02009380(target_021a0ad0, target_021e3c2c, 0, 0);
    target_02009380(target_021a0b20, target_021e3c3c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    U32(0x24c8) = target_0200b288(a + 0x24d0, target_021e3c4c, 0);
    U32(0x24cc) = target_0200b360(a + 0x24d4, target_021e3c58, 0);
    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);

    target_020114b0(a + 0x24d8, a + 0x25b0, target_021e23a8, 1, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0x2720, a + 0x27f8, target_021e3368, 0x22, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0x58d8, a + 0x59b0, target_021e2d68, 0x18, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0x7c30, a + 0x7d08, target_021e26e8, 5, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0x8438, a + 0x8510, target_021e2828, 5, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0x8c40, a + 0x8d18, target_021e2968, 0x10, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0xa418, a + 0xa4f0, target_021e14b4, 2, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0xa7d0, a + 0xa8a8, target_021e16f4, 0x14, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    target_020114b0(a + 0xc568, a + 0xc640, target_021e1534, 7, Sub(a), U32(0x24d0), U32(0x24d4), 0);

    target_02010eb0(a + 0x38, a + 0x24d8);
    target_02010eb0(a + 0x38, a + 0x2720);
    target_02010eb0(a + 0x38, a + 0x58d8);
    target_02010eb0(a + 0x38, a + 0x7c30);
    target_02010eb0(a + 0x38, a + 0x8438);
    target_02010eb0(a + 0x38, a + 0x8c40);
    target_02010eb0(a + 0x38, a + 0xa418);
    target_02010eb0(a + 0x38, a + 0xa7d0);
    target_02010eb0(a + 0x38, a + 0xc568);
    target_02010eb0(a + 0x38, a + 0xd050);

    *(u8 **)(a + 0xd0a8) = Sub(a);
    a[0xd071] = (a[0xd071] & ~1) | 1;
    (*gp)[0x34] = 0;
    target_0203753c(a + 0xc640, (*gp) + 0x1c, 0);

    target_0208b0c4(&f.buf70, 0x6600000 + (target_0200aa84(a + 0xc878) << 7), 8, 2, 4);
    f.buf70.vt[1](&f.buf70, 0);
    target_0203734c(f.buf60, &f.buf70, target_021a0a38, 0, 1);
    (*gp)[0x5a] = 0;
    target_020175e4(f.buf60, 0x20, 9, 1, 0x212, (*gp) + 0x48);
    target_02011960(a + 0xc920, (*gp)[0xa5], 0);
    if ((*gp)[0xa5] == 0) {
        target_0208b0c4(&f.buf48, 0x6600000 + (target_0200aa84(a + 0xcb58) << 7), 8, 4, 4);
        f.buf48.vt[1](&f.buf48, 0);
        target_0203734c(f.buf38, &f.buf48, target_021a0a30, 0, 2);
        (*gp)[0x47] = 0;
        target_02042e48(f.strd4, (*gp) + 0x35, 1);
        target_020175e4(f.buf38, 0x20, 0x11, 0xe, 0x412, f.strd4);
        target_0200ea20(a + 0xca90, 1);
    } else {
        target_0200ea20(a + 0xca90, 0);
    }
    target_0208b098(f.buf20, target_02008ac0(0x24) + 0x2c00, 0x18, 4, 4);
    target_0208b14c(target_02009d54(0x24), 0x18, 4, 5, 0x13, 0x20, 0x160, 0);
    target_0203734c(f.buf10, f.buf20, target_021a0a38, 0, 1);
    (*gp)[0xa3] = 0;
    {
        s8 *name = (s8 *)((*gp) + 0x5b);
        if (name != 0 && *name != 0) {
            target_0202d44c(name, f.str88);
            target_020175e4(f.buf10, 0x60, 4, 0xf, 0x211, f.str88);
        }
    }
    a[0xd15c] = 0;
    S32(0xd160) = 0;
    if ((*gp)[0x102] == 0)
        S32(0xd160) = -1;
    S32(0xd164) = S32(0xd160) + 1;
    if ((*gp)[0x102] == 0)
        S32(0xd164) = -1;
    if ((*gp)[0x102] <= 1)
        S32(0xd164) = 0;
    a[0xd168] = 0;
    target_020346e8(a + 0xd1a4, 0);
    U32(0xd1a8) = (*gp)[0x100];
    S32(0xd1ac) = (*gp)[0x101] * 10 + 0x3c;
    target_0200aa2c(a + 0xccc8, (s16)((*gp)[0x101] + 0x18));
    if ((*gp)[0x100] != 0) {
        target_0200aa2c(a + 0xce38, 0x2b);
        target_0200ea20(a + 0xcd70, 1);
    } else {
        target_0200aa2c(a + 0xce38, 0x2c);
        target_0200ea20(a + 0xcd70, 0);
    }
    for (i = (*gp)[0x102]; i < 0x18; i++) {
        target_02011960(a + 0x59b0 + i * 0x170, 0, 2);
        U32(i * 0x170 + 0x5a1c) = target_020bfc00[0];
        U32(i * 0x170 + 0x5a20) = target_020bfc00[1];
    }
    target_02011960(a + 0x2c48, 0, S32(0xd160) << 1);
    target_021e1204(a);
    ((Slot *)(a + 0x59b0 + S32(0xd160) * 0x170))->m4(0x8000);
    target_021e1310(a);
    target_02011960(a + 0x8510 + (S32(0xd1d8) + 1) * 0x170, 0, 1);
    target_0200ac00(a + 0x8510 + (S32(0xd1d8) + 1) * 0x170 + 0xc8);
    a[0x3007] = (a[0x3007] & ~1) | 1;
    target_0200a90c(a + 0x2ff0);
    a[0x9246] = 0;
    a[0x9806] = 0;
    a[0x8f66] = 1;
    a[0x9526] = 1;
    a[0x90d6] = 1;
    a[0x9696] = 1;
    a[0x8df6] = 2;
    a[0x93b6] = 2;
    if (target_020263a8() != 0) {
        target_0200ea20(a + 0xcee0, 1);
        target_0200aa2c(a + 0xcfa8, (s16)(0x126 - target_0202645c(target_020263b8())));
    } else {
        target_0200ea20(a + 0xcee0, 0);
    }
    U32(0xd1c4) = 0x800;
    target_0219f010[0xec] = 0x3f;
    *(u16 *)(a + 0x8526) = 0xa0;
    target_02012198(a + 0xd050, 1, 0x10, 1, 1);
    U32(0xd104) = target_020bfc00[0];
    U32(0xd108) = target_020bfc00[1];
}
