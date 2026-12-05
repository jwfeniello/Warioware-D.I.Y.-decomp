typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MODE(t) F32(t, 0x43e54)
#define KIND(t) F32(t, 0x43e58)

extern "C" s32 target_02039dbc(void);
extern "C" void target_02005b84(void *, s32);
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_021ebcac(void *);
extern "C" s16 target_021ec9e8[];
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021eca0c[];
extern "C" s16 target_021ec958[];
extern "C" s16 target_021ec9a0[];
extern "C" s32 target_021a2c44;
extern "C" u8 target_020c94f4[];

typedef void (*VFn)(void *);

extern "C" void ov026_021e8c38_usa_Start(u8 *self)
{
    s32 i;

    if (F8(self, 0x43e64) != 0)
        return;
    if (target_02039dbc() != 0) {
        switch (KIND(self)) {
        case 0: target_02005b84(self + 0x411c8, 0x1d0); break;
        case 1: target_02005b84(self + 0x411c8, 0x1d8); break;
        default: target_02005b84(self + 0x411c8, 0x1c8); break;
        }
        target_02005ba4(self + 0x425dc, 0x115);
    }
    (*(VFn *)(*(u8 **)self + 0xb8))(self);
    target_0200aa2c(self + 0x430bc, target_021ec9e8[MODE(self)]);
    for (i = 0; i < target_021a2c44; i++) {
        if (F8(self, 0x43e66) != 0)
            target_0200ea20(self + 0x42a34 + i * 0x170, 1);
        target_0200aa2c(self + 0x42a34 + i * 0x170 + 0xc8, target_021ec9dc[MODE(self)]);
    }
    for (i = 0; i < 3; i++)
        target_0200ea20(self + 0x425e4 + i * 0x170, 0);
    if (KIND(self) != -1)
        target_0200ea20(self + 0x43b74, 0);
    for (i = 0; i < 2; i++) {
        u8 *p = self + 0x43724 + i * 0x170;
        target_0200aa2c(p + 0xc8, target_021eca0c[MODE(self)]);
        target_0200ea20(p, 1);
    }
    target_0200aa2c(self + 0x4350c, target_021ec958[MODE(self)]);
    target_0200ea20(self + 0x43444, 1);
    target_0200aa2c(self + 0x4367c, target_021ec9a0[MODE(self)]);
    target_0200ea20(self + 0x435b4, 1);
    target_021ebcac(self);
    F32(target_020c94f4, 0x10) |= 4;
    F32(target_020c94f4, 0x138) |= 4;
}
