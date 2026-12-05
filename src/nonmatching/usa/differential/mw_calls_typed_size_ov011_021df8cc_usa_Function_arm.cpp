typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(o) (*(u8 *)(self + (o)))
#define U16(o) (*(u16 *)(self + (o)))
#define S16(o) (*(s16 *)(self + (o)))
#define U32(o) (*(u32 *)(self + (o)))
#define S32(o) (*(s32 *)(self + (o)))
#define G32(o) (*(s32 *)(target_020c94f4 + (o)))
#define OWNER (self != 0 ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(u8 *, int);

extern "C" {
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a2760[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u32 target_020bfc00[];
extern const char *target_021e5b7c[];
extern const char *target_021e5b88[];
extern char target_021e638c[];
extern char target_021e6394[];
extern char target_021e63a8[];
extern char target_021e637c[];
extern char target_021e63b4[];
extern char target_021e63c4[];
extern char target_021e63d8[];
extern char target_021e63f0[];
extern char target_021e6404[];
extern char target_021e6418[];
extern char target_021e642c[];
extern char target_021e643c[];
extern char target_021e644c[];
extern char target_021e645c[];
extern char target_021e646c[];
extern u8 target_021e5c84[];
extern u8 target_021e4320[];
extern u8 target_021e3b38[];
extern u8 target_021e6084[];
extern u8 target_021e4120[];
extern u8 target_021e5dcc[];

void target_021e0324(u8 *);
void target_02035678(u8 *);
void target_0200136c(const char *);
u32 target_02001304(const char *, int);
void target_02089fc4(void *, u32);
void target_0200c2e0(void *, int);
void target_02003b50(void *);
void target_02003e9c(void *);
int target_02007eb0(int);
void target_02007a58(void *, const char *, int);
void target_020088e0(int, const char *, int, int);
void target_0200aff0(int, const char *, int, int);
void target_02009b20(void *);
void target_02008ddc(void *, int, int);
void target_02008e20(void *, int);
void target_02008fac(void *, int, void *);
void target_02009380(void *, const char *, int, int);
u32 target_0200b288(void *, const char *, int);
u32 target_0200b360(void *, const char *, int);
void target_020114b0(void *, void *, void *, int, void *, u32, u32, int);
void target_020118bc(void *, u32, u32, int);
void target_0200aa2c(void *, int);
void target_02010eb0(void *, void *);
void target_0200ea20(void *, int);
void target_021e06b8(u8 *);
void target_02001c50(void *, u32);
void target_021e23ec(u8 *);
void target_021e24f4(u8 *);
void target_0200604c(void *, int);
void target_02005f30(void *, int);
void target_02012198(void *, int, int, int, int);

#define LOAD_PAL(slot, name) \
    target_02007a58(target_021a0a6c + 12 * target_02007eb0(slot), name, 0)

#define MAKE_LIST(a0, a1, tbl, n) \
    target_020114b0(self + (a0), self + (a1), tbl, n, OWNER, U32(0x24d0), U32(0x24d4), 0)

#define ADD_CHILD(o) target_02010eb0(self + 0x38, self + (o))
#define HIDE(o) target_0200ea20(self + (o), 0)

void ov011_021df8cc_usa_Function(u8 *self)
{
    int i;
    u32 h;
    u8 *p;
    u32 off;

    target_021e0324(self);
    target_02035678(self);
    target_0200136c(target_021e638c);
    h = target_02001304(target_021e6394, 0);
    U32(0x24d8) = h;
    target_02089fc4(self + 0x24dc, h);
    target_0200c2e0(target_021a2760, 0x3a);
    target_02003b50(target_020c94f4);
    G32(0x14) = 2;
    G32(0x13c) = 2;
    G32(0x34) = 2;
    G32(0x15c) = 2;
    G32(0x20) = 1;
    G32(0x30) = 2;
    G32(0x48) = 1;
    G32(0x148) = 1;
    G32(0x158) = 2;
    G32(0x170) = 1;
    G32(0x188) = 4;
    G32(0x64) = 2;
    G32(0x68) = 0;
    G32(0x6c) = 3;
    G32(0x18c) = 2;
    G32(0x190) = 1;
    G32(0x194) = 3;
    G32(0x198) = 0;
    G32(0x10) = 0x11;
    G32(0x138) = 0x1b;
    target_02003e9c(target_020c94f4);
    target_0200136c(target_021e63a8);

    LOAD_PAL(0x14, target_021e637c);
    LOAD_PAL(0x24, target_021e637c);
    LOAD_PAL(0x18, target_021e63b4);
    LOAD_PAL(0x28, target_021e63b4);

    target_020088e0(0x14, target_021e63c4, 0, 1);
    target_020088e0(0x15, target_021e63d8, 0, 1);
    target_020088e0(0x24, target_021e63c4, 0, 1);
    target_020088e0(0x25, target_021e63f0, 0, 0);
    target_020088e0(0x27, target_021e6404, 0, 0);
    target_0200aff0(0x10, target_021e6418, 0, 1);
    target_0200aff0(0x20, target_021e6418, 0, 1);

    for (i = 0; i < 3; i++) {
        target_02009380(self + 0x24e4 + i * 0x14, target_021e5b7c[i], 0, 0);
        target_02009380(self + 0x2520 + i * 0x14, target_021e5b88[i], 0, 0);
    }

    target_02009b20(target_021a0ad0);
    for (i = 0; i < 8; i++)
        target_021a0ad0[0x10 + i * 0x14] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02008ddc(target_021a0ad0, 2, 0);
    target_02008ddc(target_021a0b20, 2, 0);
    target_02008ddc(target_021a0af8, 2, 0);
    target_02008ddc(target_021a0b48, 2, 0);
    target_02008fac(target_021a0ad0, 0, self + 0x24e4);
    target_02008fac(target_021a0b20, 0, self + 0x24e4);
    target_02008fac(target_021a0af8, 0, self + 0x24f8);
    target_02008fac(target_021a0b48, 0, self + 0x24f8);
    target_02009380(target_021a0ae4, target_021e642c, 0, 0);
    target_02009380(target_021a0b34, target_021e643c, 0, 0);
    target_02009380(target_021a0b5c, target_021e644c, 0, 0);

    U32(0x24c8) = target_0200b288(self + 0x24d0, target_021e645c, 0);
    U32(0x24cc) = target_0200b360(self + 0x24d4, target_021e646c, 0);

    MAKE_LIST(0x255c, 0x2634, target_021e5c84, 1);
    MAKE_LIST(0x27a4, 0x287c, target_021e4320, 0x12);
    MAKE_LIST(0x11f64, 0x1203c, target_021e3b38, 3);
    MAKE_LIST(0x1248c, 0x12564, target_021e6084, 0xb);
    MAKE_LIST(0x13534, 0x1360c, target_021e4120, 8);
    MAKE_LIST(0x1418c, 0x14264, target_021e5dcc, 3);

    for (i = 0; i < 0x50; i++) {
        p = self + 0x4334 + i * 0x170;
        target_020118bc(p, U32(0x24d0), U32(0x24d4), 0);
        target_0200aa2c(p + 0xc8, 0x25);
        *(u16 *)(p + 0x16c) = 0x18;
        *(s16 *)(p + 0x14) = -0x20;
        *(s16 *)(p + 0x16) = -0x20;
        target_0200ea20(p, 0);
        target_02010eb0(self + 0x425c, p);
    }
    for (i = 0; i < 0x18; i++) {
        p = self + 0xb70c + i * 0x170;
        target_020118bc(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        target_02010eb0(self + 0xb634, p);
    }
    for (i = 0; i < 0x30; i++) {
        p = self + 0xda64 + i * 0x170;
        target_020118bc(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        target_0200ea20(p, 0);
        target_02010eb0(self + 0xd98c, p);
    }

    ADD_CHILD(0x14790);
    ADD_CHILD(0x1486c);
    ADD_CHILD(0x13534);
    ADD_CHILD(0xb634);
    ADD_CHILD(0x255c);
    ADD_CHILD(0x27a4);
    ADD_CHILD(0x11f64);
    ADD_CHILD(0x425c);
    ADD_CHILD(0x1248c);
    ADD_CHILD(0xd98c);
    ADD_CHILD(0x1418c);
    ADD_CHILD(0x146b4);

    *(u8 **)(self + 0x1470c) = OWNER;
    U8(0x146d5) |= 1;

    for (i = 0; i < 6; i++) {
        p = self + 0x287c;
        target_0200ea20(p + i * 0x170, 0);
        target_0200ea20(p + (i + 6) * 0x170, 0);
        target_0200ea20(p + (i + 12) * 0x170, 0);
    }
    for (i = 0; i < 8; i++)
        target_0200ea20(self + 0x1360c + i * 0x170, 0);

    HIDE(0x14790);
    HIDE(0x1486c);
    target_0200ea20(self + 0x12564, 1);
    p = self + 0x12564;
    ((VFn)(*(u32 **)p)[4])(p, 0xa000);
    HIDE(0x126d4);
    HIDE(0x12844);
    HIDE(0x12e04);
    HIDE(0x12f74);
    HIDE(0x130e4);
    HIDE(0x13254);
    HIDE(0x1418c);

    U8(0x14948) = 0;
    U32(0x14964) = 0;
    target_021e06b8(self);
    U32(0x14950) = 0;
    off = (*(u32 **)self)[-3];
    target_02001c50(self + 0x1494c, *(u32 *)(self + off + 0x1c));
    target_021e23ec(self);
    target_021e24f4(self);

    U32(0x15084) = 0x30000;
    G32(0x1f8) = 0x30;
    target_0200604c(target_020ca010, 0x3f);
    target_02005f30(target_020ca010, 0x242);
    target_02012198(self + 0x146b4, 1, 0x10, 1, 1);
    U32(0x14768) = target_020bfc00[0];
    U32(0x1476c) = target_020bfc00[1];

    for (i = 0; i < 6; i++) {
        p = self + 0x287c + (i + 12) * 0x170 + 0x164;
        *(u16 *)p = (u16)((*(u16 *)p & ~0xf000) | 0x6000);
    }
}
}
