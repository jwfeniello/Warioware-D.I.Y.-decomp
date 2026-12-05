/* WarioWare D.I.Y. USA ov013 021e0dc0: reset grid state (hand written). */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;

#define P(o) ((u8 *)self + (o))
#define W(o) (*(s32 *)P(o))
#define H(p) (*(u16 *)(p))

extern "C" {
void target_0202e688(...);
void target_0200ea20(...);
void target_0200aa2c(...);
void target_0200f084(...);
void target_02011960(...);
void target_020346e8(...);
void target_021e1d4c(...);
void target_0200d814(...);
void target_021e1f64(...);
void target_021e1e60(...);
void target_02005ba4(...);

extern u8 *target_021cb850;
extern u8 target_021e3440[];
extern u8 target_0219f010[];

void ov013_021e0dc0_usa_Function(void *self)
{
    s32 i;
    u8 *g = target_021cb850;
    u8 *a = P(0x30c8);
    u8 *b = P(0x7a40);
    for (i = 0; i < 0x18; i++)
        target_0202e688(g + 0x107 + i * 0x114);
    g[0x100] = 0;
    g[0x101] = 6;
    g[0x102] = 0x18;
    target_0200ea20(P(0x5b50), 1);
    target_0200ea20(P(0x5d98), 0);
    for (i = 0; i < 0x18; i++) {
        u8 *e;
        target_0200aa2c(b + (i + 0x18) * 0x170 + 0xc8, 0xaa);
        e = a + i * 0x170;
        target_0200aa2c(e + 0xc8, i != 0 ? 0x63 : 0x64);
        target_0200ea20(e, 1);
    }
    target_0200aa2c(P(0xc2e8), (s16)(target_021cb850[0x101] + 0x65));
    target_0200f084(P(0xc390), 0xa0, -0x15, 8, 4);
    *(s16 *)P(0x6bb4) = *(s16 *)(P(0x7a54) + (target_021cb850[0x102] + 0x17) * 0x170) + 0xd;
    *(s16 *)P(0x6bb6) = *(s16 *)(P(0x7a56) + (target_021cb850[0x102] + 0x17) * 0x170) - 0x20;
    if (*P(0x18628) != 0) {
        s32 x, y;
        target_02011960(P(0x54b8), 0, 0);
        x = *(s32 *)(target_021e3440 + 0x58);
        y = *(s32 *)(target_021e3440 + 0x5c) - 0x70;
        W(0x5524) = x;
        W(0x5528) = y;
        *P(0x18628) = 0;
    }
    target_0219f010[0xd3] = 0;
    target_020346e8(P(0x1862c), 0);
    target_021e1d4c(self);
    target_0200d814(P(0x6d34));
    target_0200aa2c(P(0x6dd8), target_021cb850[0x100] != 0 ? 0x4f : 0x4c);
    target_021e1f64(self);
    target_021e1e60(self);
    for (i = 0; i < 0x18; i++) {
        u8 *h1 = b + (i + 0x18) * 0x170 + 0x164;
        u8 *h2 = a + i * 0x170 + 0x164;
        if (i >= target_021cb850[0x102]) {
            H(h1) = (H(h1) & ~0xf000) | 0x2000;
            H(h2) = (H(h2) & ~0xf000) | 0x2000;
        } else {
            H(h1) = H(h1) & ~0xf000;
            H(h2) = H(h2) & ~0xf000;
        }
    }
    target_02005ba4(P(0x2578), 0x24);
}
}
