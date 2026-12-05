typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
extern s16 target_021fcef8[];
extern u8 target_021fb398[];
extern u32 target_020bfc00[];
extern u8 target_020ca010[];
extern u8 target_021a2b3c[];
extern s32 target_021a2c40;
extern s32 target_021a2c48;
extern u8 target_02208198[];
extern u8 target_02207dc4[];
extern u8 target_02207820[];
s32 target_0201168c(void *p, int idx);
void target_02037cb4(void *self, int v, int z);
void target_02037c4c(void *self, int v, int z);
void target_02005ba4(void *p, int v);
void target_02011960(void *p, int a, int b);
void target_02037d88(void *p, int a, int b, int c, int d, int e);
void target_0200ea20(void *p, int on);
void target_021ea214(void *self);
void target_020346e8(void *p, int v);
void target_020183dc(void *p);
void target_0200620c(void *p, int a, int b);
void target_021eb160(void *self);
void target_021e5240(void *self, void *p);
void target_0200aa2c(void *p, s16 v);
void target_021ea640(void *self);
void target_0200d814(void *p);
void target_021e9894(void *self);
void target_021e68f0(void *self, void *p);
void target_021eb444(void *self);
void target_02039d3c(void *self);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define CLR(off) (FLD(self, off, u8) &= ~1)
#define SET(off) (FLD(self, off, u8) = (FLD(self, off, u8) & ~1) | 1)

extern "C" void ov018_021e48b0_usa_Function(u8 *self)
{
    s32 v;
    s16 kind;
    u8 *t;
    u8 *r5;
    int i;

    v = target_0201168c(self + 0x25ec, FLD(self, 0x26c2, s16));
    if (FLD(self, 0x26c2, s16) == 2)
        v = target_0201168c(self + 0x2ca4, FLD(self, 0x2d7a, s16));
    if (FLD(self, 0x2b744, s32) != 2) {
        target_02037cb4(self, v, 0);
        FLD(self, 0x2b744, s32) = 0;
    } else {
        target_02037c4c(self, v, 0);
    }
    target_02005ba4(self + 0x2347c, 5);
    target_02011960(self + 0x342c, 0, 0);
    t = target_021fb398 + FLD(self, 0x26c2, s16) * 64;
    target_02037d88(self + 0x2207c, FLD(t, 8, s16), FLD(t, 2, s16), (s16)(FLD(t, 4, s16) + 0xc0),
                    target_021fcef8[1], target_021fcef8[2]);

    CLR(0x3fd8);
    CLR(0x4148);
    CLR(0x42b8);
    SET(0x3a18);
    SET(0x3cf8);
    SET(0x3e68);
    SET(0x168b8);
    target_0200ea20(self + 0x1a3bc, 0);
    target_0200ea20(self + 0x1a774, 0);
    target_0200ea20(self + 0x1ab2c, 0);

    FLD(self, 0x94, u32) = target_020bfc00[0];
    FLD(self, 0x98, u32) = target_020bfc00[1];
    r5 = self + 0x4b6c;
    if (FLD(r5, 0x2c, u8) & 1) {
        SET(0x35c8);
        SET(0x3738);
        SET(0x38a8);
    }
    for (i = 0; i < 0x7f; i++)
        FLD(self + 0xb08c + i * 0x170, 0x164, u16) &= ~0xc00;
    target_021ea214(self);

    if (FLD(self, 0x26c4, s16) == 3) {
        target_020346e8(self + 0x2be4c, 0);
        target_020183dc(self + 0x2bf78);
        target_0200620c(target_020ca010, 0x7f, 1);
        target_021a2b3c[5] &= ~0x20;
        target_02011960(self + 0x64f4, 0, target_021a2c40 == 1 ? 3 : 0);
        target_021eb160(self);
        if ((u32)(FLD(self, 0x2b740, s32) - 1) <= 1)
            target_021e5240(self, self + 0x44d4);
        target_0200aa2c(self + 0x470c, 0xdd);
        FLD(self, 0x4648, u8 *) = target_02208198;
        target_021ea640(self);
    }

    kind = FLD(self, 0x26c2, s16);
    if (kind == 2) {
        target_0201168c(self + 0x2ca4, FLD(self, 0x2d7a, s16));
        CLR(0x2618);
        SET(0x2cd0);
        CLR(0x32e8);
        SET(0x3458);
        CLR(0x3a18);
        CLR(0x35c8);
        CLR(0x3738);
        CLR(0x38a8);
        CLR(0x3b88);
        SET(0x3cf8);
        target_021ea640(self);
    } else if (kind == 3) {
        target_020346e8(self + 0x2be4c, -20);
        target_0200d814(self + 0x6518);
        target_02011960(self + 0x64f4, 0, 6);
        target_021eb160(self);
        if ((u32)(FLD(self, 0x2b740, s32) - 1) <= 1)
            target_021e5240(self, self + 0x44d4);
        target_02037cb4(self, v, 0);
        FLD(self, 0x4648, u8 *) = target_02207dc4;
        target_02011960(self + 0x4644, 2, 0);
        target_0200ea20(self + 0x1a3bc, 0);
        target_021ea640(self);
        FLD(self, 0x44, s32) = 0;
        FLD(self, 0x94, u32) = FLD(target_02207820, 0x398, u32);
        FLD(self, 0x98, u32) = FLD(target_02207820, 0x39c, u32) - 0x70;
        CLR(0x2618);
        target_0200ea20(self + 0x2b30, 0);
        CLR(0x32e8);
        SET(0x3458);
        CLR(0x35c8);
        CLR(0x3738);
        CLR(0x38a8);
        CLR(0x3a18);
        CLR(0x3cf8);
        CLR(0x3b88);
        target_021e9894(self);
        CLR(0x168b8);
        if (!(FLD(r5, 0x2c, u8) & 1))
            target_021e68f0(self, self + 0x4fbc);
        target_0200aa2c(self + 0x51f4, (s16)(target_021a2c48 * 3 + 0x116));
        for (i = 0; i < 0x7f; i++) {
            u16 *p = &FLD(self + 0xb08c + i * 0x170, 0x164, u16);
            *p = (*p & ~0xc00) | 0x400;
        }
    } else {
        FLD(self, 0x2b748, s16) = kind;
    }
    target_021eb444(self);
    target_02039d3c(self);
}
