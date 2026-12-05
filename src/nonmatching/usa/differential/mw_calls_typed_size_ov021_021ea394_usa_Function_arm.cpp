typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int target_020b3f68(int num, int den);
void target_0200ea20(void *obj, int on);
void target_0200a90c(void *anim);
void target_021e9458(void *obj, int x, int y);
int target_02007eb0(int id);
void target_02007bac(void *entry, u32 res, int a, int b, int c);
void target_02008a28(int id, u32 res, int a, int b);
void target_02008fac(void *ctx, int a, void *data);

extern s32 target_020c0b70;
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u32 target_021ed694[];
extern u32 target_021ed700[];
extern u32 target_021ed710[];
extern u32 target_021ed740[];
extern u32 target_021ed750[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021a0ae4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
}

#define O32(off) (*(s32 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define IDX O32(0x411f4)
#define SPR 0x170
#define FX(a, b) ((a) * (b) / 4096)
#define E32(e, off) (*(s32 *)((e) + (off)))
#define G32(off) (*(u32 *)(target_020c94f4 + (off)))
#define ENTRY(id) (target_021a0a6c + target_02007eb0(id) * 0xc)

extern "C" void ov021_021ea394_usa_Function(u8 *o, s32 t)
{
    s32 f = t >> 12;
    s32 q = target_020b3f68(target_020c0b70 << 12, 0x78);
    s32 i;

    if (f > 0x18) {
        s32 x, y;
        O32(0x45f44) += FX(q, 0x800);
        O32(0x45f38) += FX(O32(0x45f40), q);
        O32(0x45f3c) += FX(O32(0x45f44), q);
        y = O32(0x45f3c) >> 12;
        x = O32(0x45f38) >> 12;
        if (y >= 0x180 && *(u8 *)(o + 0x45f48) == 0) {
            O32(0x45f3c) = 0x180000;
            O32(0x45f44) = O32(0x45f44) * -1 / 2;
            *(u8 *)(o + 0x45f48) = 1;
            O32(0x45f40) = 0x8000;
            y = 0x180;
        }
        S16(0x43588 + IDX * SPR + 0x14) = (s16)x;
        S16(0x43588 + IDX * SPR + 0x16) = (s16)y;
        S16(0x43b48 + IDX * SPR + 0x14) = (s16)(x - 5);
        S16(0x43b48 + IDX * SPR + 0x16) = (s16)(y - 0xf6);
        if (*(u8 *)(o + 0x45f48) != 0) {
            u8 *p = o + 0x43b48 + IDX * SPR;
            *(u16 *)(p + 0xdc) = (u16)(*(u16 *)(p + 0xdc) + FX(q, 0x2aaa));
            target_0200a90c(o + 0x43b48 + IDX * SPR + 0xc8);
        }
    }

    for (i = 0; i < 7; i++) {
        u8 *p = o + 0x44108 + i * SPR;
        u8 *e;
        if (f > 0x48) {
            target_0200ea20(p, 0);
            continue;
        }
        e = o + i * 0x20 + 0x45000;
        if (f < E32(e, 0xf68))
            continue;
        E32(e, 0xf4c) += FX(q, E32(e, 0xf54));
        E32(e, 0xf50) += FX(q, E32(e, 0xf58));
        E32(e, 0xf5c) += FX(q, E32(e, 0xf60));
        target_021e9458(p, (s16)(E32(e, 0xf4c) >> 12), (s16)(E32(e, 0xf50) >> 12));
        *(s32 *)(p + 0xd4) = E32(e, 0xf5c);
        *(s32 *)(p + 0xd8) = E32(e, 0xf5c);
        target_0200a90c(p + 0xc8);
        if (E32(e, 0xf5c) > 0x2200)
            target_0200ea20(p, 0);
    }

    if (f < 0x2e || f > 0x36) {
        target_02007bac(ENTRY(0x14), target_021ed694[0x1c / 4], 0, 0, 0x40);
        target_02007bac(ENTRY(0x24), target_021ed694[0x5c / 4], 0, 0, 0x40);
        target_02008a28(0x16, target_021ed694[0xdc / 4], 0, 1);
        target_02008fac(target_021a0af8, 0, o + 0x42534);
        target_02008a28(0x26, target_021ed694[0x2c / 4], 0, 1);
        target_02008fac(target_021a0b48, 0, o + 0x42584);
    } else {
        s32 k = (f - 0x2e) / 2;
        if (k > 3)
            k = 3;
        target_02007bac(ENTRY(0x14), target_021ed740[k], 0, 0, 0x40);
        target_02007bac(ENTRY(0x24), target_021ed750[k], 0, 0, 0x40);
        target_02008a28(0x16, target_021ed700[k], 0, 1);
        target_02008fac(target_021a0af8, 0, o + 0x425d4 + k * 0x14);
        target_02008a28(0x26, target_021ed710[k], 0, 1);
        target_02008fac(target_021a0b48, 0, o + 0x42624 + k * 0x14);
    }

    if (f > 0x5c && IDX != 0) {
        s32 k;
        G32(0x10) |= 2;
        k = 4 - (f - 0x5c) / 2;
        if (k < 1)
            k = 1;
        target_02008fac(target_021a0ae4, 0, o + 0x42764 + k * 0x14);
        target_021a0ad0[0x24] = 1;
    } else if (f > 5) {
        s32 k;
        G32(0x10) |= 2;
        k = f - 6;
        if (k > 5)
            k = 5;
        target_02008fac(target_021a0ae4, 0, o + 0x42764 + k * 0x14);
        target_021a0ad0[0x24] = 1;
    }

    G32(0x138) |= 2;
    if (f > 4)
        target_02008fac(target_021a0b34, 0, o + 0x4287c);
    else if (f > 2)
        target_02008fac(target_021a0b34, 0, o + 0x42868);
    else
        target_02008fac(target_021a0b34, 0, o + 0x42854);
    target_021a0ad0[0x74] = 1;
}
