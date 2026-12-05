typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

extern "C" {
int target_020b3f68(int num, int den);
u64 target_020b4174(u32 num, u32 den);
u32 target_01ff8024(void *rng);
int target_01ff80b4(void *rng, int lo, int hi);
void target_0200ea20(void *obj, int on);
void target_0200aa2c(void *anim, int id);
void target_0200a90c(void *anim);
void target_02005ba4(void *p, int v);
void target_021e42ec(void *o, void *p);

extern s32 target_020c0b70;
extern u8 target_020c94f4[];
extern s32 target_021a2c44;
extern u8 target_01ffe200[];
extern s16 target_020ba9c0[];
}

#define O32(off) (*(s32 *)(o + (off)))
#define O16(off) (*(u16 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define IDX O32(0x411f4)
#define SPR 0x170
#define RNG target_01ffe200
#define UMOD(a, b) ((u32)(target_020b4174((a), (b)) >> 32))
#define SET_BITS(p) (*(u16 *)((p) + 0x164) = (u16)((*(u16 *)((p) + 0x164) & ~0xc00) | 0x400))

extern "C" void ov021_021e9b64_usa_Function(u8 *o)
{
    s32 perm[7];
    u32 vals[7];
    s32 q;
    s32 i;

    *(s32 *)(target_020c94f4 + 0x64) = 0;
    *(s32 *)(target_020c94f4 + 0x68) = 1;
    *(s32 *)(target_020c94f4 + 0x6c) = 2;
    q = target_020b3f68(target_020c0b70 << 12, 0x78);

    for (i = 0; i < 3; i++)
        target_0200ea20(o + 0x43138 + i * SPR, 1);
    for (i = 0; i < 4; i++)
        target_0200ea20(o + 0x43588 + i * SPR, i < target_021a2c44 ? 1 : 0);

    target_0200aa2c(o + 0x43588 + IDX * SPR + 0xc8, 0xd);
    O32(0x43684 + IDX * SPR) = q;
    target_0200aa2c(o + 0x43b48 + IDX * SPR + 0xc8, 0xb);
    O32(0x43c44 + IDX * SPR) = q;
    target_0200ea20(o + 0x43b48 + IDX * SPR, 1);
    {
        s32 off = IDX * SPR;
        s16 x = S16(0x43588 + off + 0x14);
        s16 y = (s16)(S16(0x43588 + off + 0x16) - 0x100);
        S16(0x43b48 + off + 0x14) = (s16)(x - 5);
        S16(0x43b48 + off + 0x16) = (s16)(y + 10);
    }
    SET_BITS(o + 0x43b48 + IDX * SPR);
    S16(0x43c24 + IDX * SPR) = 0;
    target_0200a90c(o + 0x43b48 + IDX * SPR + 0xc8);

    for (i = 0; i < 7; i++)
        perm[i] = i;
    for (i = 6; i > 0; i--) {
        u32 j = UMOD(target_01ff8024(RNG), i + 1);
        s32 t = perm[i];
        perm[i] = perm[j];
        perm[j] = t;
    }
    for (i = 0; i < 7; i++)
        vals[i] = (target_01ff8024(RNG) & 0x1fff) + (perm[i] << 13);

    for (i = 0; i < 7; i++) {
        u8 *p = o + 0x44108 + i * SPR;
        u8 *e;
        s32 r;
        s32 m;
        s32 a;
        target_0200ea20(p, 1);
        S16(0x4411c + i * SPR) = 0x80;
        S16(0x4411e + i * SPR) = 0x46;
        r = target_01ff80b4(RNG, -0x1000, 0x1000);
        *(s16 *)(p + 0xdc) = (s16)r;
        *(s32 *)(p + 0xd4) = 0x30;
        *(s32 *)(p + 0xd8) = 0x30;
        target_0200a90c(p + 0xc8);
        SET_BITS(p);
        *(s32 *)(p + 0xfc) = q;
        e = o + i * 0x20 + 0x45000;
        *(s32 *)(e + 0xf4c) = 0x80000;
        *(s32 *)(e + 0xf50) = 0x46000;
        if (i == 0) {
            m = 0;
        } else {
            target_01ff8024(RNG);
            m = 3;
        }
        a = (s32)(u16)vals[i] >> 4;
        *(s32 *)(e + 0xf54) = m * target_020ba9c0[a * 2 + 1];
        *(s32 *)(e + 0xf58) = m * target_020ba9c0[a * 2];
        *(s32 *)(e + 0xf5c) = 0x30;
        *(s32 *)(e + 0xf60) = 0xaa;
        *(s32 *)(e + 0xf64) = r;
        *(s32 *)(e + 0xf68) = (s32)UMOD(target_01ff8024(RNG), 3) + (7 - i) * 4 - 1;
    }

    target_0200aa2c(o + 0x44be0, 7);
    target_0200ea20(o + 0x44b18, 1);
    SET_BITS(o + 0x44b18);
    O32(0x44c14) = q;
    O32(0x45f38) = S16(0x4359c + IDX * SPR) << 12;
    O32(0x45f3c) = S16(0x4359e + IDX * SPR) << 12;
    O32(0x45f40) = 0;
    O32(0x45f44) = 0;
    *(u8 *)(o + 0x45f48) = 0;
    target_02005ba4(o + 0x42890, 0x24b);
    target_021e42ec(o, o + 0x42890);
}
