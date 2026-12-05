typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MODE(t) (((s32 *)(t))[0x43e54 / 4])
#define KIND(t) F32(t, 0x43e58)

extern "C" void target_021ec7dc(void *, void *);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200aa2c(void *, s16);
extern "C" void target_02005bb0(void *, s32);
extern "C" void target_02005b84(void *, s32);
extern "C" s32 target_02039dbc(void);
extern "C" void target_021ebcac(void *);
extern "C" s16 target_021ec9dc[];
extern "C" s16 target_021ec988[];
extern "C" s16 target_021ec934[];
extern "C" s16 target_021eca00[];
extern "C" s16 target_021eca0c[];
struct G94 { u8 pad[0x10]; s32 flags; };
extern "C" G94 target_020c94f4;

struct W { u8 head[0xc8]; u8 image[0xa8]; };
extern "C" void ov026_021e9328_usa_Function(u8 *self)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        u8 *p = self + 0x42a34 + i * 0x170;
        target_021ec7dc(self, p + 0xc8);
        target_0200ea20(p, 0);
    }
    for (i = 0; i < F32(self, 0x411f4); i++) {
        if (F8(self, 0x43e66) != 0)
            target_0200ea20(((W *)(self + 0x42a34))[i].head, 1);
        target_0200aa2c(((W *)(self + 0x42a34))[i].image, (s16)(target_021ec9dc[MODE(self)] + 2));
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
    for (s32 k = 0; k < 2; k++) {
        W *p = &((W *)(self + 0x43724))[k];
        target_0200aa2c(p->image, (s16)(target_021eca0c[MODE(self)] + 3));
        target_0200ea20(p->head, 1);
        target_021ec7dc(self, p->image);
    }
    target_02005bb0(self + 0x411c8, 1);
    if (target_02039dbc() != 0) {
        switch (KIND(self)) {
        case 2: target_02005b84(self + 0x411c8, 0x1c9); break;
        case 0: target_02005b84(self + 0x411c8, 0x1d1); break;
        case 1: target_02005b84(self + 0x411c8, 0x1d9); break;
        default: target_02005b84(self + 0x411c8, 0x1c9); break;
        }
    }
    target_021ebcac(self);
    target_020c94f4.flags |= 2;
    target_02005bb0(self + 0x425dc, 0);
}
