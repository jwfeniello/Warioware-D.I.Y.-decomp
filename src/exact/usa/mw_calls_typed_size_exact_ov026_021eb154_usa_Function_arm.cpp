typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MODE(t) (((s32 *)(t))[0x43e54/4])
#define KIND(t) F32(t, 0x43e58)

struct Entry { u32 a; u16 *p; u32 c; };

extern "C" void target_02005bb0(void *, s32);
extern "C" void target_02005b84(void *, s32);
extern "C" void target_02005ba4(void *, s32);
extern "C" s32 target_02039dbc(void);
extern "C" void target_0200136c(void *);
extern "C" s32 target_02007eb0(s32);
extern "C" void target_02007a58(void *, void *, s32);
extern "C" void target_021ec074(void *);
extern "C" void target_02010eb0(void *, void *);
extern "C" void target_021ebcac(void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" u8 target_021eda88[];
extern "C" Entry target_021a0a6c[];
extern "C" u8 target_021eda94[];
extern "C" u8 target_021edaa0[];
extern "C" u8 target_021edaac[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec994[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec940[];
extern "C" s16 target_021ec910[];

extern "C" void ov026_021eb154_usa_Function(u8 *self)
{
    s32 j, i;

    target_02005bb0(self + 0x411c8, 0x10);
    if (target_02039dbc() != 0) {
        switch (KIND(self)) {
        case 2: target_02005b84(self + 0x411c8, 0x1c8); break;
        case 0: target_02005b84(self + 0x411c8, 0x1d0); break;
        case 1: target_02005b84(self + 0x411c8, 0x1d8); break;
        default: target_02005b84(self + 0x411c8, 0x1c8); break;
        }
        target_02005ba4(self + 0x425dc, 0x115);
    }
    target_0200136c(target_021eda88);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x14)], target_021eda94, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x24)], target_021eda94, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x18)], target_021edaa0, 0);
    target_02007a58(&target_021a0a6c[target_02007eb0(0x28)], target_021edaac, 0);
    target_021ec074(self);
    target_02010eb0(self + 0x262c, self + 0x43164);
    for (i = 0; i < 3; i++)
        target_02010eb0(self + 0x262c, self + 0x425e4 + i * 0x170);
    for (i = 0; i < 4; i++)
        target_02010eb0(self + 0x262c, self + 0x42a34 + i * 0x170);
    target_02010eb0(self + 0x262c, self + 0x42ff4);
    for (i = 0; i < 2; i++)
        target_02010eb0(self + 0x262c, self + 0x43724 + i * 0x170);
    for (i = 0; i < 2; i++)
        target_02010eb0(self + 0x262c, self + 0x43444 + i * 0x170);
    target_02010eb0(self + 0x262c, self + 0x43a04);
    target_021ebcac(self);
    for (i = 0; i < 3; i++)
        target_0200ea20(self + 0x425e4 + i * 0x170, 0);
    for (j = 0; j < 4; j++) {
        u8 *p = self + 0x42a34 + j * 0x170;
        target_0200aa2c(p + 0xc8, target_021ec9dc[MODE(self)]);
        target_0200ea20(p, 0);
    }
    target_0200aa2c(self + 0x430bc, target_021ec994[MODE(self)]);
    target_0200aa2c(self + 0x437ec, (s16)(target_021eca0c[MODE(self)] + 5));
    target_0200aa2c(self + 0x4395c, (s16)(target_021eca0c[MODE(self)] + 5));
    target_0200aa2c(self + 0x4350c, target_021ec940[MODE(self)]);
    target_0200aa2c(self + 0x4367c, target_021ec910[MODE(self)]);
}
