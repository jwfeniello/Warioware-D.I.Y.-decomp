typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_021dffd4(u8 *self);
void target_02035678(u8 *self);
void target_0200c2e0(void *a, int b);
void target_02003b50(void *a);
void target_02003e9c(void *a);
void target_0200136c(void *a);
int target_02007eb0(int a);
void target_02007a58(void *a, void *b, int c);
void target_020088e0(int a, void *b, int c, int d);
void target_0200aff0(int a, void *b, int c, int d);
void target_02009b20(void *a);
void target_02008ddc(void *a, int b, int c);
void target_02008e20(void *a, int b);
void target_02009380(void *a, void *b, int c, int d);
int target_0200b288(void *a, void *b, int c);
int target_0200b360(void *a, void *b, int c);
void target_01ff8540(void *a, void *b, int c, int d);
void target_020085c0(int a, int b);
void target_02011ddc(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
void target_020114b0(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
void target_02011dbc(void *a, void *b, int x, int y);
void target_02010eb0(void *a, void *b);
int target_02046d6c(void *a);
void target_02039d9c(u8 *self);
void target_02045e50(void *a);
void target_020118bc(void *a, int b, int c, int d);
void target_0200ea20(void *a, int b);
void target_02046ca8(void *a, int b, int c, int d, int e);
int target_0200c3cc(void *a, int b);
void target_02038de4(u8 *self, int b);
void target_02011cc8(void *a, int b);
int target_021e2044(u8 *self);
void target_0200aa2c(void *a, int b);
int target_02039a64(u8 *self, void *b, void *c, int d);
int target_021dff98(void *a, int b);
void target_02011960(void *a, int b, int c);
void target_0200f3b4(void *a, int b, int c, void *d, int e, int f);
void target_021e1df0(u8 *self);
void target_021e1f64(u8 *self);
void target_021e1e60(u8 *self);
void target_021e1684(u8 *self);
void target_020346e8(void *a, int b);
void target_0200604c(void *a, int b);
int target_02039dbc(void);
void target_02005f30(void *a, int b);
void target_02012198(void *a, int b, int c, int d, int e);

extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern s32 target_021a2c24;
extern u8 target_021e4224[];
extern u8 target_021a0a6c[];
extern u8 target_021e4230[];
extern u8 target_021e423c[];
extern u8 target_021e4248[];
extern u8 target_021e4254[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021e4260[];
extern u8 target_021e426c[];
extern void *target_021e3460[];
extern u8 target_021e4278[];
extern u8 target_021e4284[];
extern u8 target_021e4290[];
extern u8 target_021e429c[];
extern u8 target_021e42b0[];
extern u8 target_021e42c4[];
extern u8 target_021e21ac[];
extern u8 target_021e3a64[];
extern u8 target_021e3b64[];
extern u8 target_021e3664[];
extern u8 target_021e35e4[];
extern u8 target_021e36e4[];
extern u8 target_021e3624[];
extern u8 target_021e23ac[];
extern u8 target_021e25ac[];
extern u8 target_021e222c[];
extern u8 target_021e3440[];
extern u8 target_021e216c[];
extern u8 *target_021cb850;
extern u8 target_021cad24[];
extern s32 target_020bfc00[];
extern u8 target_021a2b5e;
extern u8 target_020ca010[];
}

#define F(o) (self + (o))
#define W(o) (*(s32 *)(self + (o)))
#define H(o) (*(u16 *)(self + (o)))
#define SH(o) (*(s16 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define BASE (self ? self + 0x38 : (u8 *)0)
#define G32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#define LOAD_A(o) target_02007a58(target_021a0a6c + target_02007eb0(o) * 12, \
    target_021e4230, 0)
#define LOAD_B(o) target_02007a58(target_021a0a6c + target_02007eb0(o) * 12, \
    target_021e423c, 0)

#define INIT_SPR(a, b, tbl, n) target_020114b0(F(a), F(b), tbl, n, BASE, W(0x24d0), W(0x24d4), 0)

extern "C" void ov013_021df0e0_usa_Function(u8 *self)
{
    int i;
    u8 *g;

    target_021dffd4(self);
    target_02035678(self);
    target_0200c2e0(target_021a2760, 0xc);
    target_0200c2e0(target_021a2760, 0xd);
    target_02003b50(target_020c94f4);
    G32(target_020c94f4, 0x130) = 0;
    G32(target_020c94f4, 0x188) = 1;
    G32(target_020c94f4, 0x14c) = 1;
    G32(target_020c94f4, 0x158) = 4;
    G32(target_020c94f4, 0x190) = 1;
    G32(target_020c94f4, 0x10) = 0x17;
    G32(target_020c94f4, 0x138) = 0x13;
    if (target_021a2c24 == 1)
        G32(target_020c94f4, 0x138) = 0x13 & ~2;
    target_02003e9c(target_020c94f4);
    target_0200136c(target_021e4224);

    LOAD_A(0x14);
    LOAD_A(0x24);
    LOAD_B(0x18);
    LOAD_B(0x28);
    target_020088e0(0x14, target_021e4248, 0, 1);
    target_020088e0(0x24, target_021e4248, 0, 1);
    target_0200aff0(0x10, target_021e4254, 0, 1);
    target_0200aff0(0x20, target_021e4254, 0, 1);

    target_02009b20(target_021a0ad0);
    target_02008ddc(target_021a0b34, 3, 0);
    for (i = 0; i < 8; i++)
        target_021a0ad0[0x10 + i * 0x14] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02009380(target_021a0ad0, target_021e4260, 0, 0);
    target_02009380(target_021a0b20, target_021e426c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;

    for (i = 0; i < 2; i++)
        target_02009380(F(0x2528) + i * 0x14, target_021e3460[i], 0, 0);

    W(0x24c8) = target_0200b288(F(0x24d0), target_021e4278, 0);
    W(0x24cc) = target_0200b360(F(0x24d4), target_021e4284, 0);
    target_0200136c(target_021e4290);
    target_01ff8540(F(0x24d8), target_021e429c, 0, 0);
    target_02009380(F(0x2500), target_021e42b0, 0, 0);
    target_02009380(F(0x2514), target_021e42c4, 0, 0);

    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x24, 0);
    target_020085c0(0x25, 0);
    target_020085c0(0x26, 0);
    target_020085c0(0x27, 0);
    target_020085c0(0x27, 1);

    target_02011ddc(F(0x2588), F(0x2670), target_021e21ac, 2, BASE, W(0x24d0), W(0x24d4), 0);
    INIT_SPR(0x2958, 0x2a30, target_021e3a64, 4);
    INIT_SPR(0x2ff0, 0x30c8, target_021e3b64, 0x1b);
    INIT_SPR(0x5798, 0x5870, target_021e3664, 2);
    INIT_SPR(0x5b50, 0x5c28, target_021e35e4, 1);
    INIT_SPR(0x5d98, 0x5e70, target_021e36e4, 2);
    INIT_SPR(0x6150, 0x6228, target_021e3624, 1);
    INIT_SPR(0x6398, 0x6470, target_021e23ac, 8);
    INIT_SPR(0x7968, 0x7a40, target_021e25ac, 0x34);
    INIT_SPR(0x6ff0, 0x70c8, target_021e222c, 6);

    target_02011dbc(F(0x2588), BASE, G32(target_021e3440, 0xf8),
                    G32(target_021e3440, 0xfc) - 0x70);

    target_02010eb0(F(0x38), F(0x2588));
    target_02010eb0(F(0x38), F(0x2958));
    target_02010eb0(F(0x38), F(0x2ff0));
    target_02010eb0(F(0x38), F(0x5798));
    target_02010eb0(F(0x38), F(0x5b50));
    target_02010eb0(F(0x38), F(0x5d98));
    target_02010eb0(F(0x38), F(0x6150));
    target_02010eb0(F(0x38), F(0x7968));
    target_02010eb0(F(0x38), F(0x6398));
    target_02010eb0(F(0x38), F(0x6ff0));
    target_02010eb0(F(0x38), F(0xc500));
    target_02010eb0(F(0x38), F(0xcfd8));
    target_02010eb0(F(0x38), F(0xc84));
    target_02010eb0(F(0x38), F(0x19c));
    target_02010eb0(F(0x38), F(0xc76c));
    target_02010eb0(F(0x38), F(0xedc));
    target_02010eb0(F(0x38), F(0xc8dc));
    target_02010eb0(F(0x38), F(0xc690));
    target_02010eb0(F(0x38), F(0xcccc));

    if (target_02046d6c(F(0xcccc))) {
        u8 *obj;
        target_02039d9c(self);
        target_02045e50(F(0xc8dc));
        *(u8 **)F(0xc934) = BASE;
        target_020118bc(F(0xc76c), W(0x24d0), W(0x24d4), 0);
        obj = F(0xc76c);
        (*(void (**)(void *, void *, void *))(*(u8 **)obj + 0x38))(obj, target_021e216c, BASE);
        target_0200ea20(F(0xc76c), 0);
        B(0xc784) = 1;
        target_02046ca8(F(0xcccc), W(0x24d0), W(0x24d4), 0, 0xc4);
        *(u8 **)F(0xcd24) = BASE;
        *(u8 **)F(0xcde4) = F(0xc690);
        *(u8 **)F(0xcde8) = F(0xedc);
        *(u8 **)F(0xcdec) = F(0xc76c);
        *(u8 **)F(0xcdf0) = F(0xc8dc);
        *(u8 **)F(0xcde0) = F(0x19c);
        *(u8 **)F(0xcddc) = F(0x2500);
        H(0xcda4) = 0x200;
    }

    target_02038de4(self, target_0200c3cc(target_021a2760, 0xd0001));
    B(0x2334) = 1;
    target_0200ea20(F(0x2ff0), 1);
    target_0200ea20(F(0x5798), 0);
    *(u8 **)F(0xd030) = BASE;
    target_0200ea20(F(0xcfd8), 0);
    target_02011cc8(F(0x2588), (s16)W(0x18624));

    for (i = 0; i < 2; i++) {
        u16 *p = (u16 *)(F(0x2670) + i * 0x174 + 0x164);
        int bit = (i != W(0x18624)) ? 1 : 0;
        *p = (u16)((*p & ~0xc00) | ((u32)((bit & 0xff) << 30) >> 20));
    }

    if (target_021e2044(self)) {
        target_0200ea20(F(0x5b50), 1);
        target_0200ea20(F(0x5d98), 0);
    } else {
        target_0200ea20(F(0x5b50), 0);
        target_0200ea20(F(0x5d98), 1);
    }
    target_0200ea20(F(0x6150), 0);

    target_020118bc(F(0xc500), W(0x24d0), W(0x24d4), 0);
    H(0xc514) = 0x80;
    H(0xc516) = 0x6c;
    *(u8 **)F(0xc558) = BASE;
    target_0200ea20(F(0xc500), 0);
    *(u8 **)F(0xc6e8) = BASE;
    B(0xc6b1) |= 1;

    for (i = 0x17; i >= 0; i--) {
        u8 *e = F(0x7a40) + (i + 0x18) * 0x170;
        target_0200aa2c(e + 0xc8, (s16)(i + 0xac));
        if (target_02039a64(self, target_021cb850 + 0x107 + i * 0x114, e + 0xc8, 0) == 0) {
            target_0200aa2c(e + 0xc8, 0xaa);
            g = target_021cb850;
            if (i >= g[0x102]) {
                target_0200ea20(F(0x30c8) + i * 0x170, 0);
            } else if (target_021dff98(g + 0x100, i) == 0) {
                u8 *o = F(0x30c8) + i * 0x170;
                if (i != 0)
                    target_0200aa2c(o + 0xc8, 0x63);
                else
                    target_0200aa2c(o + 0xc8, 0x64);
            }
        }
    }

    if (target_021cb850[0x102] != 0) {
        SH(0x6bb4) = *(s16 *)(self + (target_021cb850[0x102] + 0x17) * 0x170 + 0x7a54) + 0xd;
        SH(0x6bb6) = *(s16 *)(self + (target_021cb850[0x102] + 0x17) * 0x170 + 0x7a56) - 0x20;
    }
    target_0200aa2c(F(0xc2e8), (s16)(target_021cb850[0x101] + 0x65));
    if (target_021cb850[0x100] != 0) {
        target_0200aa2c(F(0xc458), 0x78);
        target_02011960(F(0x6d10), 0, 3);
    } else {
        target_0200ea20(F(0xc390), 0);
    }

    if (target_021a2c24 == 3) {
        target_0200aa2c(F(0x6988), 0x46);
    } else {
        int v;
        if (target_021a2c24 == 1)
            v = 2;
        else
            v = G32(target_021cad24, 0xb34);
        target_02011960(F(0x68c0), 0, v);
    }
    B(0x6dee) = 1;
    target_0200f3b4(F(0x6470), 0x48, 8, BASE, target_020bfc00[0], target_020bfc00[1]);
    target_021e1df0(self);
    target_021e1f64(self);
    target_021e1e60(self);

    for (i = 0; i < 0x18; i++) {
        u16 *a = (u16 *)(F(0x7a40) + (i + 0x18) * 0x170 + 0x164);
        u16 *b = (u16 *)(F(0x30c8) + i * 0x170 + 0x164);
        if (i >= target_021cb850[0x102]) {
            *a = (u16)((*a & ~0xf000) | 0x2000);
            *b = (u16)((*b & ~0xf000) | 0x2000);
        } else {
            *a = (u16)(*a & ~0xf000);
            *b = (u16)(*b & ~0xf000);
        }
    }

    target_02011960(F(0x6a30), 0, target_021a2c24);
    target_021e1684(self);
    target_020346e8(F(0x1862c), 0);
    W(0x18630) = target_021cb850[0x100];
    {
        int v = target_021cb850[0x101];
        W(0x18634) = (v == -1) ? 0x78 : v * 10 + 0x3c;
    }

    if (target_021a2b5e == 0) {
        target_0200604c(target_020ca010, 0x17);
        if (target_02039dbc())
            target_02005f30(target_020ca010, 0x162);
    }
    if (target_021a2c24 == 3) {
        target_0200ea20(F(0x6470), 0);
        G32(target_020c94f4, 0x138) &= ~2;
    }
    target_02012198(F(0xc690), 1, 0x10, 1, 1);
    W(0xc744) = target_020bfc00[0];
    W(0xc748) = target_020bfc00[1];
}
