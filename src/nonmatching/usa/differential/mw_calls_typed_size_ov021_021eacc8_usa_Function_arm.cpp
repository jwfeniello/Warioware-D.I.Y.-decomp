typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void target_0200ea20(void *obj, int on);
void target_021ed220(void *o, int v);
void target_021ed250(void *o, int v);
void target_021ed1b4(void *o, int v);
int target_020059d8(void *p);
void target_02005ba4(void *p, int v);
void target_02005b84(void *p, int v);
int target_02007eb0(int id);
void target_02007bac(void *entry, u32 res, int a, int b, int c);
void target_02007b0c(void *entry, void *res, int a);
void target_02008a28(int id, void *res, int a, int b);
void target_02008a28(int id, void *res, int a, int b);
void target_02008fac(void *ctx, int a, void *data);
void target_0200b1c0(void *ctx, int a, void *data, int b, int c);
u32 target_01ff8024(void *rng);

extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_021a0a6c[];
extern u32 target_021ed694[];
extern s32 target_021ed548[];
extern u8 target_021a0af8[];
extern u8 target_021a0b48[];
extern u8 target_021a0ae4[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b70[];
extern u8 target_0220f108[];
extern u8 target_0220a6ec[];
extern u8 target_0220cd34[];
extern u8 target_0220b370[];
extern u8 target_021eee54[];
extern u8 target_02200440[];
extern u8 target_01ffe200[];
}

#define O32(off) (*(s32 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define SPR 0x170
#define STATE O32(0x461ac)
#define G32(off) (*(u32 *)(target_020c94f4 + (off)))
#define ENTRY(id) (target_021a0a6c + target_02007eb0(id) * 0xc)

#define SET_GROUPS(on)                                         \
    do {                                                       \
        s32 i_;                                                \
        for (i_ = 0; i_ < 4; i_++) {                           \
            target_0200ea20(o + 0x43588 + i_ * SPR, on);       \
            target_0200ea20(o + 0x43b48 + i_ * SPR, on);       \
        }                                                      \
        for (i_ = 0; i_ < 3; i_++)                             \
            target_0200ea20(o + 0x43138 + i_ * SPR, on);       \
        target_0200ea20(o + 0x44b18, on);                      \
        target_0200ea20(o + 0x44f68, on);                      \
    } while (0)

#define SET_SCORE(k)                                           \
    do {                                                       \
        target_02008fac(target_021a0ae4, 0, o + 0x42764 + (k) * 0x14); \
        target_021a0ad0[0x24] = 1;                             \
    } while (0)

extern "C" void ov021_021eacc8_usa_Function(u8 *o, s32 t)
{
    s32 f = t >> 12;
    s32 i;

    switch (STATE) {
    case 0:
        if (f >= 0x66) {
            s32 k = f - 0x66 + 1;
            if (k > 5)
                k = 5;
            SET_SCORE(k);
        }
        if (f >= 0x6e) {
            s32 n = (f - 0x6e) * 5 + 6;
            target_021ed220(o, n);
            if (n > 6) {
                for (i = 0; i < 4; i++) {
                    target_0200ea20(o + 0x43588 + i * SPR, 0);
                    target_0200ea20(o + 0x43b48 + i * SPR, 0);
                }
                for (i = 0; i < 3; i++)
                    target_0200ea20(o + 0x43138 + i * SPR, 0);
                target_0200ea20(o + 0x44b18, 0);
                target_0200ea20(o + 0x44f68, 0);
            }
        }
        if (f >= 10) {
            S16(0x44f7c) = (s16)(S16(0x44f7c) - 7);
            if (S16(0x44f7c) < 0xb4)
                S16(0x44f7c) = 0xb4;
        }
        break;
    case 1: {
        s32 r = f - 0x76;
        if (target_020059d8(target_020c97d8)) {
            if ((*(u8 *)(o + 0x45548) >> 3) & 1)
                target_02005ba4(o + 0x42890, 0x12e);
            target_0200ea20(o + 0x45528, 0);
            target_0200ea20(o + 0x45ae8, 1);
            target_0200ea20(o + 0x45c58, 1);
            target_0200ea20(o + 0x45dc8, 1);
        }
        target_021ed250(o, r >= 0xe6 ? -((r - 0xe6) << 3) : 0);
        break;
    }
    case 2: {
        s32 s = f - 0x166;
        if (s < 3) {
            s32 n = s * 8 - 0x10;
            target_021ed220(o, n);
            for (i = 0; i < 4; i++)
                target_0200ea20(o + 0x43588 + i * SPR, 1);
            if (n <= 6) {
                for (i = 0; i < 4; i++)
                    target_0200ea20(o + 0x43588 + i * SPR, 1);
                for (i = 0; i < 3; i++)
                    target_0200ea20(o + 0x43138 + i * SPR, 1);
                target_0200ea20(o + 0x44b18, 1);
                target_0200ea20(o + 0x44f68, 1);
            }
        }
        if (s >= 0x4c) {
            s32 k = 5 - (s - 0x4c) / 2;
            if (k < 1)
                k = 1;
            SET_SCORE(k);
        }
        if (s > 0x56) {
            S16(0x44f7c) = (s16)(S16(0x44f7c) + 7);
            if (S16(0x44f7c) > 0x130)
                S16(0x44f7c) = 0x130;
        }
        break;
    }
    }

    switch (STATE) {
    case 0: {
        s32 v;
        s32 r;
        s32 sel;
        s32 j;
        if (f < 0x76)
            return;
        G32(0x10) &= ~2;
        G32(0x138) &= ~2;
        target_02007b0c(ENTRY(0x14), target_0220f108, 0);
        target_02007b0c(ENTRY(0x24), target_0220f108, 0);
        target_02008a28(0x16, target_0220a6ec, 0, 1);
        target_02008a28(0x26, target_0220cd34, 0, 1);
        target_02008fac(target_021a0af8, 0, o + 0x42674);
        target_02008fac(target_021a0b48, 0, o + 0x42688);
        SET_GROUPS(0);
        target_02007b0c(ENTRY(0x18), target_0220f108, 0);
        target_0200b1c0(target_021a0b70, 0x10, target_0220b370, 0, 1);
        v = O32(0x411fc) - 1;
        if (v < 0)
            v = 0;
        if (v > 8)
            v = 9;
        r = target_01ff8024(target_01ffe200) & 0xff;
        sel = 0;
        for (j = 0; j < 8; j++) {
            s32 w = target_021ed548[v * 8 + j];
            if (r < w) {
                sel = j;
                break;
            }
            r -= w;
        }
        target_021ed1b4(o, sel);
        for (i = 0; i < 10; i++)
            target_0200ea20(o + 0x450d8 + i * SPR, i <= 6 ? 1 : 0);
        STATE = 1;
        target_02005b84(o + 0x411c8, 0x1c4);
        break;
    }
    case 1:
        if (f < 0x166)
            return;
        G32(0x10) |= 2;
        G32(0x138) |= 2;
        G32(0x11c) = 2;
        G32(0x120) = 4;
        G32(0x118) = 1;
        G32(0x244) = 2;
        G32(0x248) = 4;
        G32(0x240) = 1;
        target_02007bac(ENTRY(0x14), target_021ed694[0x1c / 4], 0, 0, 0x40);
        target_02007bac(ENTRY(0x24), target_021ed694[0x5c / 4], 0, 0, 0x40);
        target_02008a28(0x16, (void *)target_021ed694[0xdc / 4], 0, 1);
        target_02008fac(target_021a0af8, 0, o + 0x42534);
        target_02008a28(0x26, (void *)target_021ed694[0x2c / 4], 0, 1);
        target_02008fac(target_021a0b48, 0, o + 0x42584);
        target_02007b0c(ENTRY(0x18), target_021eee54, 0);
        target_0200b1c0(target_021a0b70, 0x10, target_02200440, 0, 1);
        S16(0x44f7c) = 0xb4;
        S16(0x44f7e) = 0x82;
        for (i = 0; i < 10; i++)
            target_0200ea20(o + 0x450d8 + i * SPR, 0);
        STATE = 2;
        target_02005b84(o + 0x411c8, 0x1c5);
        break;
    }
}
