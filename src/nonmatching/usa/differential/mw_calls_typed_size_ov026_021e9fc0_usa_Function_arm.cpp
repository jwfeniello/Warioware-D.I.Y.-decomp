typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MODE(t) F32(t, 0x43e54)

struct Entry { u32 a; u16 *p; u32 c; };

extern "C" void target_0200136c(void *);
extern "C" u8 target_021eda88[];
extern "C" s32 target_02007eb0(s32);
extern "C" void target_02007a58(void *, void *, s32);
extern "C" s32 target_021e428c(void *);
extern "C" void target_021ec7dc(void *, void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_021ebcac(void *);
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec988[];
extern "C" s16 target_021ec934[];
extern "C" s16 target_021eca00[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec9e8[];
extern "C" s16 target_021ec958[];
extern "C" s16 target_021ec9a0[];
extern "C" u8 target_020c94f4[];

extern "C" void ov026_021e9fc0_usa_Function(u8 *self)
{
    s32 i;

    F32(target_020c94f4, 0x10) &= ~1;
    F32(target_020c94f4, 0x138) &= ~1;
    F32(target_020c94f4, 0x10) |= 2;
    target_0200136c(target_021eda88);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x14)], target_021eda94, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x24)], target_021eda94, 0);
    if (target_021e428c(self) == 0) {
        for (i = 0; i < 4; i++) {
            u8 *p = self + 0x42a34 + i * 0x170;
            target_021ec7dc(self, p + 0xc8);
            target_0200ea20(p, 0);
        }
        for (i = 0; i < F32(self, 0x411f4); i++) {
            if (F8(self, 0x43e66) != 0)
                target_0200ea20(self + 0x42a34 + i * 0x170, 1);
            target_0200aa2c(self + 0x42a34 + i * 0x170 + 0xc8, (s16)(target_021ec9dc[MODE(self)] + 2));
        }
        target_0200aa2c(self + 0x430bc, target_021ec988[MODE(self)]);
        target_0200ea20(self + 0x42ff4, 1);
        target_021ec7dc(self, self + 0x430bc);
        target_0200aa2c(self + 0x4350c, target_021ec934[MODE(self)]);
        target_0200ea20(self + 0x43444, 1);
        target_021ec7dc(self, self + 0x4350c);
        target_0200aa2c(self + 0x4367c, target_021eca00[MODE(self)]);
        target_0200ea20(self + 0x435b4, 1);
        target_021ec7dc(self, self + 0x4367c);
        for (i = 0; i < 2; i++) {
            u8 *p = self + 0x43724 + i * 0x170;
            target_0200aa2c(p + 0xc8, (s16)(target_021eca0c[MODE(self)] + 3));
            target_0200ea20(p, 1);
            target_021ec7dc(self, p + 0xc8);
        }
        target_021ebcac(self);
        F32(target_020c94f4, 0x10) |= 2;
    } else {
        for (i = 0; i < 4; i++) {
            if (F8(self, 0x43e66) != 0)
                target_0200ea20(self + 0x42a34 + i * 0x170, i < F32(self, 0x411f4) + 1 ? 1 : 0);
            target_0200aa2c(self + 0x42a34 + i * 0x170 + 0xc8, target_021ec9dc[MODE(self)]);
        }
        target_0200aa2c(self + 0x430bc, target_021ec9e8[MODE(self)]);
        target_0200aa2c(self + 0x4350c, target_021ec958[MODE(self)]);
        target_0200aa2c(self + 0x4367c, target_021ec9a0[MODE(self)]);
        for (i = 0; i < 2; i++)
            target_0200aa2c(self + 0x43724 + i * 0x170 + 0xc8, target_021eca0c[MODE(self)]);
        target_021ebcac(self);
    }
}
