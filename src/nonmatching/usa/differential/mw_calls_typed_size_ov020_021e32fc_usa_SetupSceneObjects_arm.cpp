typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define F16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define FU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define OWNER(self) ((self) != 0 ? (self) + 0x38 : (u8 *)0)
#define SET_MODE9(p, o) (FU16(p, o) = (u16)((FU16(p, o) & ~0xf000) | 0x9000))
#define VSLOT(obj, off) (*(void **)(*(u8 **)(obj) + (off)))
#define VCALL0(obj, off) ((VFn1)VSLOT(obj, off))(obj)

typedef void (*VFn1)(u8 *);

extern "C" {
extern s32 target_021a2c44;
extern u32 target_021a2c38;
extern u32 target_021a2c80;
extern s32 target_020c0b70;
extern u8 target_020c94f4[];
extern u8 target_020bfc00[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a84[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021e77e0[];
extern u8 target_021e7a94[];
extern u8 target_021e790c[];
void target_02007a24(u8 *, s32, u8 *);
void target_01ff87cc(u8 *, s32, s32);
void target_01ff87e8(u8 *, s32, s32, s32);
void target_02008ddc(u8 *, s32, s32);
void target_02008e20(u8 *, s32);
void target_02008fc8(u8 *, s32, u8 *, s32, s32);
void target_020086c4(s32, s32);
void target_02010eb0(u8 *, u8 *);
void target_020118bc(u8 *, s32, s32, s32);
void target_0200aa2c(u8 *, s32);
void target_0200a90c(u8 *);
void target_0200ea20(u8 *, s32);
void target_020116a4(u8 *, s32);
void target_020114b0(u8 *, u8 *, u8 *, s32, u8 *, s32, s32, s32);
void target_021e4e28(u8 *);
void target_021e089c(u8 *, s32);
void target_021e3cc0(u8 *);
}

#define PLACE(self, obj, x, y) \
    F16(self, (obj) + 0x14) = (x); \
    F16(self, (obj) + 0x16) = (y); \
    target_02010eb0((self) + 0x6c84, (self) + (obj))

extern "C" void ov020_021e32fc_usa_SetupSceneObjects(u8 *self) {
    s32 i;
    u8 *g = target_020c94f4;

    F32(self, 0x411f4) = target_021a2c44;
    F8(self, 0x41208) = 0;
    F32(g, 0x10) = 0x1d;
    F32(g, 0x138) = 0x1d;
    F32(g, 0x64) = 0;
    F32(g, 0x18c) = 0;
    F32(g, 0x6c) = 0;
    F32(g, 0x194) = 0;
    F32(g, 0x48) = 4;
    F32(g, 0x170) = 4;
    F32(g, 0x60) = 6;
    F32(g, 0x188) = 6;
    F32(g, 0xb4) = 0;
    F32(g, 0xb8) = 0;
    F32(g, 0x1dc) = 0;
    F32(g, 0x1e0) = 0;
    F32(g, 0xc4) = 0;
    F32(g, 0xc8) = 0;
    F32(g, 0x1ec) = 0;
    F32(g, 0x1f0) = 0;
    target_02007a24(target_021a0a6c, 0x120, self + 0x25a8);
    target_02007a24(target_021a0a84, 0x120, self + 0x25a8);
    target_02007a24(target_021a0a78, 0x120, self + 0x25b4);
    target_02007a24(target_021a0a90, 0x120, self + 0x25b4);
    if (target_021a2c38 == 2 || target_021a2c38 == 10) {
        if (target_021a2c80 <= 4)
            target_01ff87cc(self + 0x2558, 0x34, 0);
    }
    target_01ff87e8(self + 0x2580, 0x18, 0, 0x10000);
    target_02008ddc(target_021a0ad0, 1, 0);
    target_02008ddc(target_021a0af8, 1, 0);
    target_02008ddc(target_021a0b20, 1, 0);
    target_02008ddc(target_021a0b48, 1, 0);
    target_02008fc8(target_021a0ad0, 0, self + 0x2618, 0x780, 0x600);
    target_02008fc8(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b48, 0);
    F8(target_021a0ad0, 0x10) = 1;
    F8(target_021a0ad0, 0x38) = 1;
    F8(target_021a0ad0, 0x4c) = 1;
    F8(target_021a0ad0, 0x60) = 1;
    F8(target_021a0ad0, 0x88) = 1;
    F8(target_021a0ad0, 0x9c) = 1;
    *(u16 *)FP(target_021a0a6c, 4) = 0;
    *(u16 *)FP(target_021a0a6c, 0x1c) = 0;
    target_020086c4(0x16, 0);
    target_020086c4(0x17, 0);
    target_020086c4(0x26, 0);
    target_020086c4(0x27, 0);
    VCALL0(self + 0x2704, 0x24);
    VCALL0(self + 0x6684, 0x24);
    VCALL0(self + 0x6bac, 0x24);
    VCALL0(self + 0x6c84, 0x24);
    VCALL0(self + 0x2c2c, 0x24);
    VCALL0(self + 0x262c, 0x24);
    FP(self, 0x275c) = OWNER(self);
    for (i = 14; i >= 0; i--)
        target_02010eb0(self + 0x2704, self + 0x3f83c + i * 0x118);
    target_02010eb0(self + 0x2704, self + 0x27dc);
    target_02010eb0(self + 0x2704, self + 0x294c);
    target_02010eb0(self + 0x2704, self + 0x2abc);

    target_020118bc(self + 0x27dc, F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
    F16(self, 0x27f0) = 0x80;
    F16(self, 0x27f2) = 0xc0;
    SET_MODE9(self, 0x2940);
    F32(self, 0x28d0) = 0;

    target_020118bc(self + 0x294c, F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
    target_0200aa2c(self + 0x2a14, 3);
    SET_MODE9(self, 0x2ab0);
    F16(self, 0x2960) = 0x10;
    F16(self, 0x2962) = 0x9a;
    target_0200ea20(self + 0x294c, 0);

    target_020118bc(self + 0x2abc, F32(self, 0x24e0), F32(self, 0x24e4), 0x280);
    target_0200aa2c(self + 0x2b84, 1);
    F8(self, 0x2b9b) |= 1;
    target_0200a90c(self + 0x2b84);
    SET_MODE9(self, 0x2c20);
    F16(self, 0x2ad0) = 0x80;
    F16(self, 0x2ad2) = 0x60;

    FP(self, 0x2b14) = OWNER(self);
    F32(self, 0x2b18) = F32(target_020bfc00, 0);
    F32(self, 0x2b1c) = F32(target_020bfc00, 4);
    for (i = 0; i < 0x28; i++) {
        u8 *rec = self + i * 0x170;
        u8 *obj = rec + 0x2d04;
        target_020118bc(obj, F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
        target_0200aa2c(obj + 0xc8, 0xf);
        SET_MODE9(obj, 0x164);
        F8(rec, 0x2dc0) = (u8)i;
        FP(rec, 0x2d5c) = OWNER(self);
        target_02010eb0(self + 0x2c2c, obj);
    }
    FP(self, 0x2c84) = OWNER(self);
    target_020116a4(self + 0x2c2c, 0);

    target_020118bc(self + 0xd3f4, F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
    target_0200aa2c(self + 0xd4bc, 0xd);
    SET_MODE9(self, 0xd558);
    F16(self, 0xd408) = 0xe3;
    F16(self, 0xd40a) = 0xe;
    F16(self, 0xd40e) = 0x18;
    F16(self, 0xd410) = 8;
    FP(self, 0xd44c) = OWNER(self);
    F32(self, 0xd460) = F32(target_021e77e0, 0xb8);
    F32(self, 0xd464) = F32(target_021e77e0, 0xbc) - 0x70;
    target_0200ea20(self + 0xd3f4, 0);

    target_020114b0(self + 0x6684, self + 0x675c, target_021e7a94, 3, OWNER(self),
                    F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
    target_020114b0(self + 0x6c84, self + 0x6d5c, target_021e790c, 2, OWNER(self),
                    F32(self, 0x24d0), F32(self, 0x24d4), 0x200);
    if (target_021a2c38 == 10) {
        target_0200ea20(self + 0x6a3c, 0);
        F16(self, 0x68e0) = 0x80;
    }
    target_0200ea20(self + 0x6bac, 0);
    FP(self, 0x6c04) = OWNER(self);
    for (i = 0; i < 3; i++)
        SET_MODE9(self + 0x675c + i * 0x170, 0x164);
    for (i = 0; i < 2; i++)
        SET_MODE9(self + 0x6d5c + i * 0x170, 0x164);
    target_0200ea20(self + 0x6684, 0);
    target_0200ea20(self + 0x6c84, 0);
    FP(self, 0x6cdc) = OWNER(self);

    F16(self, 0xc9b8) = 8;
    F16(self, 0xc9ba) = 0x18;
    F16(self, 0xca94) = 0xf8;
    F16(self, 0xca96) = 0xb0;
    F32(self, 0xcd10) = 1;
    PLACE(self, 0xcc38, 0x80, 0x38);
    F16(self, 0xcfbc) = 0x8f;
    F16(self, 0xcfbe) = 0x6e;
    F32(self, 0xd080) = 1;
    target_02010eb0(self + 0x6c84, self + 0xcfa8);
    F16(self, 0xd32c) = 0x90;
    F16(self, 0xd32e) = 0x6f;
    F32(self, 0xd3f0) = 1;
    target_02010eb0(self + 0x6c84, self + 0xd318);
    F32(self, 0xcc34) = 1;
    PLACE(self, 0xcb5c, 0x80, 0x1e);
    PLACE(self, 0xcd14, 0x80, 0x50);
    PLACE(self, 0xcdf0, 0x80, 0x6e);
    PLACE(self, 0xcecc, 0x80, 0x8c);
    PLACE(self, 0xd084, 0x94, 0x51);
    PLACE(self, 0xd160, 0x94, 0x6f);
    PLACE(self, 0xd23c, 0x94, 0x8d);

    FP(self, 0xd5bc) = OWNER(self);
    F8(self, 0xd585) |= 1;
    target_021e4e28(self + 0x409ac);
    target_021e089c(self + 0xd640, target_020c0b70);
    VCALL0(self, 0xb8);
    target_021e3cc0(self);
}
