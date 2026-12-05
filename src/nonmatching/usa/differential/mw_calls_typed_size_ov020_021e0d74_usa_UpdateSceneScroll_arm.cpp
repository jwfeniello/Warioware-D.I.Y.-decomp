typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define FU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(signed char *)((u8 *)(p) + (o)))

extern "C" {
extern u32 target_021a2c38;
extern u32 target_021a2c80;
extern u8 target_020c94f4[];
extern u8 target_020bfc00[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b20[];
s32 target_021e4870(u8 *);
s32 target_021e4c80(u8 *);
void target_0200274c(s32);
void target_02010eb0(u8 *, u8 *);
void target_020118bc(u8 *, s32, s32, s32);
void target_0200ea20(u8 *, s32);
void target_02008ddc(u8 *, s32, s32);
void target_02008e20(u8 *, s32);
void target_02008fc8(u8 *, s32, u8 *, s32, s32);
void target_021e32fc(u8 *);
void target_021e32a8(u8 *);
}

typedef void (*VFn1)(u8 *);
typedef void (*VFn2)(u8 *, u8 *);
#define VSLOT(obj, off) (*(void **)(*(u8 **)(obj) + (off)))

#define FREE_FIELD(self, off) \
    if (F32(self, off) != 0) { \
        target_0200274c(F32(self, off)); \
        F32(self, off) = 0; \
    }

extern "C" void ov020_021e0d74_usa_UpdateSceneScroll(u8 *self) {
    s32 limit;
    s32 a;
    s32 b;
    s32 i;

    F32(self, 0x411e8) = F32(self, 0x411e4);
    limit = 0xb6;
    F32(self, 0x411e4) = F32(self, 0x411e4) + 0x1000;
    if (target_021a2c38 == 2 || target_021a2c38 == 10) {
        if (target_021a2c80 > 4)
            limit = 0x14a;
    }
    if (F32(target_020c94f4, 0xc) == 0 && target_021e4870(self) != 0)
        a = 1;
    else
        a = 0;
    b = F32(self, 0x411e4) >= (limit << 12);
    if (a != 0 || b != 0) {
        FREE_FIELD(self, 0x24e8);
        FREE_FIELD(self, 0x24ec);
        if (target_021e4c80(self) == 0) {
            FREE_FIELD(self, 0x24f8);
            FREE_FIELD(self, 0x24fc);
            ((VFn1)VSLOT(self + 0x703c, 0x24))(self + 0x703c);
            ((VFn2)VSLOT(self + 0x38, 0x40))(self + 0x38, self + 0x703c);
        } else {
            ((VFn1)VSLOT(self + 0x703c, 0x24))(self + 0x703c);
            for (i = 0; i < 8; i++) {
                u8 *rec = self + i * 0x174;
                u8 *obj = rec + 0xbe04;
                target_02010eb0(self + 0x703c, obj);
                target_020118bc(obj, F32(self, 0x2500), 0, 0x300);
                F8(rec, 0xbf77) = -1;
                FU16(obj, 0x164) &= ~0xc00;
                F16(rec, 0xbf70) = 0x28;
                F32(rec, 0xbe0c) = 0;
                F32(rec, 0xbeb8) = F32(target_020bfc00, 0);
                F32(rec, 0xbebc) = F32(target_020bfc00, 4);
                F16(obj, 0x38) = 0;
                F16(obj, 0x3a) = 0;
                F16(rec, 0xbe18) = 0;
                F16(rec, 0xbe1a) = -0x20;
                target_0200ea20(obj, 0);
            }
        }
        F32(target_020c94f4, 0x14) = 0;
        F32(target_020c94f4, 0x13c) = 0;
        F32(target_020c94f4, 0xb4) = 0;
        F32(target_020c94f4, 0xb8) = 0;
        F32(target_020c94f4, 0x1dc) = 0;
        F32(target_020c94f4, 0x1e0) = 0;
        target_02008ddc(target_021a0ad0, 1, 0);
        target_02008ddc(target_021a0b20, 1, 0);
        target_02008fc8(target_021a0ad0, 0, self + 0x2618, 0x780, 0x600);
        target_02008fc8(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    }
    if (a != 0) {
        target_021e32fc(self);
        return;
    }
    if (b != 0) {
        target_021e32a8(self);
        return;
    }
    target_02008e20(target_021a0ad0, 0);
    target_02008e20(target_021a0b20, 0);
    if ((s16)(F16(self, 0x7052) + F16(self, 0x7076)) > 0xc0) {
        target_02008fc8(target_021a0ad0, 0x880, self + 0x2618, 0, 0x780);
        target_02008fc8(target_021a0b20, 0xe80, self + 0x2618, 0, 0x180);
        return;
    }
    target_02008fc8(target_021a0ad0, 0, self + 0x2618, 0x780, 0x600);
    target_02008fc8(target_021a0ad0, 0x880, self + 0x2618, 0, 0x780);
    target_02008fc8(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    target_02008fc8(target_021a0b20, 0xe80, self + 0x2618, 0, 0x180);
}
