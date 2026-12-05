/* ov018 021e2770: large scene setup routine (hand written from retail disassembly). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern "C" {
extern u8 *target_021a2c50;
extern u8 *target_021a2be8;
extern s32 target_021a2be4;
extern s32 target_021a2c48;
extern s32 target_021a2bac;
extern s32 target_021a2c40;
extern s32 target_021a2c24;
extern s32 target_020c0b60;
extern u8 target_020c0b57;
extern s32 target_020bfc00[2];
extern u8 target_021cad24[];
extern u8 target_02207820[];
extern u8 target_020c94f4[];
extern u8 target_021a2760[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b34[];
extern u8 target_021a0b20[];
extern u8 target_021a0a6c[];
extern u8 target_020ca010[];
extern u8 target_0220a098[];
extern u8 target_0220a0cc[];
extern u8 target_0220a0dc[];
extern u8 target_0220a0e8[];
extern u8 target_0220a0f4[];
extern u8 target_0220a100[];
extern u8 target_0220a110[];
extern u8 target_0220a120[];
extern u8 target_0220a130[];
extern u8 target_0220a140[];
extern u8 target_0220a150[];
extern u8 target_0220a160[];
extern u8 target_0220a16c[];
extern u8 target_0220a178[];
extern u8 target_0220a184[];
extern u8 target_0220a194[];
extern u8 target_0220a1a4[];
extern u8 target_0220a1b4[];
extern u8 target_0220a1c4[];
extern u8 target_0220a1d4[];
extern u8 target_0220a1e8[];
extern u8 target_0220a1fc[];
extern u8 target_0220a208[];
extern u8 target_0220a21c[];
extern u8 target_0220a230[];
extern u8 target_021fb398[];
extern u8 target_021fb318[];
extern u8 target_02208798[];
extern u8 target_02208158[];
extern u8 target_02208258[];
extern u8 target_021fb498[];
extern u8 target_021fb198[];
extern u8 target_021fc1f8[];
extern u8 target_021fcf78[];
extern u8 target_021fb658[];
extern u8 target_021fb218[];
extern u8 target_021fb298[];
extern u8 target_021fba78[];
extern u8 target_021fb13c[];
extern u8 target_02208398[];
extern u8 target_02208598[];
extern u8 target_021fb158[];

s32 target_021e47a4(...);
s32 target_02035678(...);
s32 target_0200c2e0(...);
s32 target_021e973c(...);
s32 target_02003b50(...);
s32 target_02003e9c(...);
s32 target_02009b20(...);
s32 target_02008ddc(...);
s32 target_02009bc8(...);
s32 target_0200136c(...);
s32 target_020088e0(...);
s32 target_02007f08(...);
s32 target_02009380(...);
s32 target_0200aff0(...);
s32 target_0200b288(...);
s32 target_0200b360(...);
s32 target_02008e20(...);
s32 target_02035b5c(...);
s32 target_020118bc(...);
s32 target_0200f53c(...);
s32 target_02011c68(...);
s32 target_02011dbc(...);
s32 target_0200ee2c(...);
s32 target_0200e360(...);
s32 target_0200f610(...);
s32 target_02010eb0(...);
s32 target_0200f520(...);
s32 target_0200f640(...);
s32 target_0200f558(...);
s32 target_0200ea20(...);
s32 target_02011960(...);
s32 target_0200d75c(...);
s32 target_020114b0(...);
s32 target_0200f3b4(...);
s32 target_0200f4f8(...);
s32 target_021dee60(...);
s32 target_0200aa2c(...);
s32 target_021de834(...);
s32 target_01ff82f0(...);
s32 target_01ff8398(...);
s32 target_02016854(...);
s32 target_020169b0(...);
s32 target_02016860(...);
s32 target_0200c3cc(...);
s32 target_02038e58(...);
s32 target_02039814(...);
s32 target_02039548(...);
s32 target_0203984c(...);
s32 target_02039934(...);
s32 target_021ec084(...);
s32 target_021f7fc0(...);
s32 target_020346e8(...);
s32 target_02018318(...);
s32 target_02046d6c(...);
s32 target_02039d9c(...);
s32 target_02045e50(...);
s32 target_02046ca8(...);
s32 target_020085c0(...);
s32 target_021ea214(...);
s32 target_02011cc8(...);
s32 target_021dee6c(...);
s32 target_021def24(...);
s32 target_0203753c(...);
s32 target_021ea350(...);
s32 target_021ea7ec(...);
s32 target_021eaa44(...);
s32 target_021eac94(...);
s32 target_021eadfc(...);
s32 target_021eae58(...);
s32 target_021eaeac(...);
s32 target_021eaf00(...);
s32 target_021eaf3c(...);
s32 target_021eb444(...);
s32 target_021eb0cc(...);
s32 target_02012198(...);
s32 target_0200604c(...);
}

typedef void (*VFunc)(u8 *, u8 *, u8 *);

#define W(o) (*(s32 *)(p + (o)))
#define WP(o) (*(u8 **)(p + (o)))
#define H(o) (*(s16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
#define GW(o) (*(s32 *)(target_02207820 + (o)))
#define CAST(x) ((x) != 0 ? (x) + 0x38 : (u8 *)0)
#define INIT(o) target_020118bc((o), W(0x24d0), W(0x24d4), 0)
#define VCALL(o, t) ((VFunc)(*(u8 ***)(o))[0x38 / 4])((o), (t), CAST(p))
#define ROW(g) (target_021a2c50 + (g) * 0x114)

/* Loop: init, virtual setup from table, append to list (02010eb0). */
#define LOOP_ADD(base, stride, n, tbl, list)                                  \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = p + (base) + i * (stride);                                    \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        target_02010eb0(p + (list), o);                                       \
    }

/* Same, clearing bit 0x20 of byte 0x20 before appending. */
#define LOOP_ADD_CLR(base, stride, n, tbl, list)                              \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = p + (base) + i * (stride);                                    \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        o[0x20] &= ~0x20;                                                     \
        target_02010eb0(p + (list), o);                                       \
    }

/* Loop of 0x174-sized items added with 02011c68. */
#define LOOP_C68(base, n, tbl, list, extra)                                   \
    for (i = 0; i < (n); i++) {                                               \
        u8 *o = p + (base) + i * 0x174;                                       \
        INIT(o);                                                              \
        VCALL(o, (tbl) + i * 64);                                             \
        extra;                                                                \
        target_02011c68(p + (list), o, 1, 0, 0);                              \
    }

extern "C" void ov018_021e2770_usa_Function(u8 *p)
{
    s32 i;
    s32 j;

    target_021e47a4(p);
    target_02035678(p);
    target_0200c2e0(target_021a2760, 0x12);
    target_0200c2e0(target_021a2760, 0x13);
    if (target_021a2c50 == 0) {
        u8 *v = *(u8 **)(target_021cad24 + 0xb2c);
        target_021a2be8 = v;
        target_021a2c50 = v + 0xb95a;
    }
    if (target_021a2be4 >= 0) {
        target_021e973c(p);
        if (target_021a2c48 != 4) {
            for (i = 0; i < 0x20; i++) {
                ROW(target_021a2bac)[target_021a2c48 * 32 + i + 7] =
                    (s8)ROW(target_021a2be4)[target_021a2c48 * 32 + i + 7];
            }
        } else {
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 0x20; i++) {
                    ROW(target_021a2bac)[j * 32 + i + 0x87] =
                        (s8)ROW(target_021a2be4)[j * 32 + i + 0x87];
                }
            }
        }
        ROW(target_021a2bac)[target_021a2c48 + 0x107] = ROW(target_021a2be4)[target_021a2c48 + 0x107];
        ROW(target_021a2bac)[target_021a2c48 + 0x10c] = ROW(target_021a2be4)[target_021a2c48 + 0x10c];
        ROW(target_021a2bac)[target_021a2c48 + 0x111] = ROW(target_021a2be4)[target_021a2c48 + 0x111];
    }

    {
        u8 *q = target_020c94f4;
        target_02003b50(q);
        *(s32 *)(q + 0x4) = 3;
        *(s32 *)(q + 0x138) = 0x17;
        *(s32 *)(q + 0x34) = 1;
        *(s32 *)(q + 0x60) = 5;
        *(s32 *)(q + 0x158) = 3;
        *(s32 *)(q + 0x170) = 3;
        *(s32 *)(q + 0x64) = 1;
        *(s32 *)(q + 0x6c) = 3;
        *(s32 *)(q + 0x70) = 0;
        *(s32 *)(q + 0x244) = 0xf;
        B(0x2b768) = 0;
        *(s32 *)(q + 0x124) = *(s8 *)(p + 0x2b768);
        *(s32 *)(q + 0x128) = 0x10 - *(s8 *)(p + 0x2b768);
        *(s32 *)(q + 0x254) = *(s8 *)(p + 0x2b768);
        target_02003e9c(q);
    }

    target_02009b20(target_021a0ad0);
    target_02008ddc(target_021a0af8, 3, 0);
    target_02008ddc(target_021a0b34, 1, 0);
    target_02009bc8(target_021a0ad0);
    target_0200136c(target_0220a098);
    target_020088e0(0x34, target_0220a0cc, 0, 1);
    target_02007f08(target_021a0a6c, 0x34, target_0220a0dc, 0);
    target_02007f08(target_021a0a6c, 0x38, target_0220a0e8, 0);
    target_02009380(target_021a0b20, target_0220a0f4, 0, 0);
    target_0200aff0(0x10, target_0220a100, 0, 1);
    target_0200aff0(0x20, target_0220a110, 0, 1);
    W(0x24c8) = target_0200b288(p + 0x24d0, target_0220a120, 1);
    W(0x24cc) = target_0200b360(p + 0x24d4, target_0220a130, 1);
    W(0x24d8) = target_0200b288(p + 0x24e0, target_0220a140, 1);
    W(0x24dc) = target_0200b360(p + 0x24e4, target_0220a150, 1);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02009380(p + 0x2524, target_0220a160, 0, 0);
    target_02009380(p + 0x2538, target_0220a16c, 0, 0);
    target_02009380(p + 0x254c, target_0220a178, 0, 0);
    target_02009380(p + 0x2560, target_0220a184, 0, 0);
    target_02009380(p + 0x2574, target_0220a194, 0, 0);
    target_02009380(p + 0x2588, target_0220a1a4, 0, 0);
    target_02009380(p + 0x259c, target_0220a1b4, 0, 0);
    target_02009380(p + 0x25b0, target_0220a1c4, 0, 0);
    target_02009380(p + 0x25c4, target_0220a1d4, 0, 0);
    target_02009380(p + 0x25d8, target_0220a1e8, 0, 0);
    target_0200136c(target_0220a1fc);
    target_02009380(p + 0x24e8, target_0220a208, 0, 0);
    target_02009380(p + 0x24fc, target_0220a21c, 0, 0);
    target_02009380(p + 0x2510, target_0220a230, 0, 0);
    target_02035b5c();

    LOOP_C68(0x26d4, 4, target_021fb398, 0x25ec, target_0200f53c(o, 0x20));
    target_02011dbc(p + 0x25ec, CAST(p), GW(0x268), GW(0x26c) - 0x70);
    target_0200f53c(p + 0x25ec, 0x20);
    target_0200ee2c(p + 0x2b30, target_021a2c48 != 4);
    target_0200e360(p + 0x2b30);

    LOOP_C68(0x2d8c, 2, target_021fb318, 0x2ca4, (void)0);
    target_02011dbc(p + 0x2ca4, CAST(p), GW(0x260), GW(0x264) - 0x70);
    target_0200f610(p + 0x2ca4, 0x20);
    target_0200f53c(p + 0x2d8c, 0x20);
    target_0200f53c(p + 0x2f00, 0x20);

    LOOP_ADD(0x314c, 0x170, 0xd, target_02208798, 0x3074);
    target_0200f520(p + 0x359c, 0x30);
    target_0200f520(p + 0x387c, 0x30);
    target_0200f520(p + 0x370c, 0x30);
    target_0200f640(p + 0x314c, 0x20);
    target_0200f558(p + 0x32bc, 0x20);
    target_0200f640(p + 0x342c, 0x20);
    target_0200f520(p + 0x39ec, 0x30);
    target_0200f520(p + 0x3ccc, 0x30);
    target_0200f610(p + 0x3fac, 0x20);
    target_0200f610(p + 0x411c, 0x20);
    target_0200f610(p + 0x428c, 0x20);
    target_0200f53c(p + 0x3b5c, 0x20);
    target_0200ea20(p + 0x39ec, target_020c0b60 == -1);
    target_0200ea20(p + 0x3b5c, target_020c0b60 != -1);

    LOOP_ADD(0x44d4, 0x170, 4, target_02208158, 0x43fc);
    target_02011960(p + 0x47b4, target_020c0b57 == 0, 0);

    LOOP_ADD(0x4b6c, 0x170, 5, target_02208258, 0x4a94);
    W(0x4bf8) = GW(0x258);
    W(0x4bfc) = GW(0x25c) - 0x70;
    W(0x4c00) = GW(0x250);
    W(0x4c04) = GW(0x254) - 0x70;
    B(0x4b8c) |= 0x80;
    target_0200ea20(p + 0x4cdc, 0);
    {
        s16 y = (s16)(0x46 - W(0x2b774) * 13);
        u8 *o4 = p + 0x4b6c;
        u8 *o5 = p + 0x4e4c;
        u8 *o6 = p + 0x4cdc;
        o4[0x2c] |= 1;
        o5[0x2c] |= 1;
        o6[0x2c] |= 1;
        target_0200d75c(o4 + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(o4 + 0x24, 8, -1, 0, (s32)y, 0);
        target_0200d75c(o5 + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(o5 + 0x24, 8, -1, 0, (s32)y, 0);
        target_0200d75c(o6 + 0x24, 0, -1, 0, 0, 4);
        target_0200d75c(o6 + 0x24, 8, -1, 0, (s32)y, 0);
    }

    target_020114b0(p + 0x529c, p + 0x5374, target_021fb498, 7, CAST(p), W(0x24e0), W(0x24e4), 0);
    B(0x52bc) &= ~0x20;
    target_02011960(p + 0x57c4, 0, target_021a2c24);
    target_0200ea20(p + 0x5934, target_020c0b60 != -1);
    target_0200ea20(p + 0x5aa4, target_021a2c40 == 1);
    target_0200ea20(p + 0x5c14, target_020c0b60 != -1);
    if (target_021a2bac != -1)
        target_02011960(p + 0x5934, 0, target_021a2bac);
    if (target_021a2c40 != -1)
        target_02011960(p + 0x5aa4, 0, target_021a2c40);
    if (target_020c0b60 != -1)
        target_02011960(p + 0x5c14, 0, target_020c0b60);

    target_020114b0(p + 0x5d84, p + 0x5e5c, target_021fb198, 2, CAST(p), W(0x24d0), W(0x24d4), 0);
    B(0x5da4) |= 0x80;
    target_0200ea20(p + 0x5e5c, 0);
    target_020114b0(p + 0x613c, p + 0x6214, target_021fc1f8, 0x36, CAST(p), W(0x24e0), W(0x24e4), 0);
    B(0x615c) |= 0x80;
    target_0200ea20(p + 0x6664, 0);
    target_0200ea20(p + 0xa884, 1);
    H(0x63be) = (s16)(target_021a2c48 * 0x18);
    target_02011960(p + 0x64f4, 0, target_021a2c40 == 1 ? 3 : 0);
    B(0x615c) &= ~0x20;
    B(0x5da4) &= ~0x20;
    target_0200f3b4(p + 0xae44, 0x20, 8, CAST(p), target_020bfc00[0], target_020bfc00[1]);

    LOOP_ADD_CLR(0xb08c, 0x170, 0x80, target_021fcf78, 0xafb4);
    LOOP_ADD_CLR(0x16964, 0x170, 8, target_021fb658, 0x1688c);
    target_0200f4f8(p + 0x1688c, 0x20);
    target_02010eb0(p + 0xafb4, p + 0x1688c);
    B(0xafd4) |= 0x80;
    H(0xafc8) = (s16)(0x78 - W(0x2b74c) * 12);
    H(0xafca) = 0x54;
    B(0xafd4) &= ~0x20;

    for (i = 0; i < 0x20; i++) {
        u8 *o = p + 0x175bc + i * 0x170;
        INIT(o);
        H(i * 0x170 + 0x175d0) = H(i * 0x170 + 0xb0a0);
        o[0x20] &= ~0x10;
        o[0x20] &= ~0x20;
        target_02010eb0(p + 0x174e4, o);
    }
    target_0200ea20(p + 0x174e4, 0);
    H(0x174f8) = (s16)(0x78 - W(0x2b74c) * 12);
    H(0x174fa) = 0x54;

    LOOP_ADD(0x1a494, 0x170, 2, target_021fb218, 0x1a3bc);
    target_0200ea20(p + 0x1a3bc, 0);
    LOOP_ADD(0x1a84c, 0x170, 2, target_021fb298, 0x1a774);
    target_0200ea20(p + 0x1a774, 0);
    LOOP_ADD(0x1ac04, 0x170, 10, target_021fba78, 0x1ab2c);
    target_0200ea20(p + 0x1ab2c, 0);

    H(0x21c20) = 0x78;
    H(0x21c22) = 0x54;
    H(0x21c26) = 0x60;
    H(0x21c28) = 0x4c;
    WP(0x21c64) = CAST(p);
    W(0x21c78) = GW(0x248);
    W(0x21c7c) = GW(0x24c) - 0x70;
    W(0x21c90) = GW(0x240);
    W(0x21c94) = GW(0x244) - 0x70;
    W(0x21c80) = GW(0x238);
    W(0x21c84) = GW(0x23c) - 0x70;
    W(0x21c98) = GW(0x230);
    W(0x21c9c) = GW(0x234) - 0x70;
    W(0x21ca0) = GW(0x228);
    W(0x21ca4) = GW(0x22c) - 0x70;
    W(0x21c88) = GW(0x220);
    W(0x21c8c) = GW(0x224) - 0x70;
    B(0x21c2d) |= 8;
    H(0x21ce8) = 0x10;
    H(0x21cea) = 0x54;
    H(0x21cee) = 8;
    H(0x21cf0) = 0x4c;
    WP(0x21d2c) = CAST(p);
    W(0x21d40) = GW(0x218);
    W(0x21d44) = GW(0x21c) - 0x70;
    W(0x21d58) = GW(0x210);
    W(0x21d5c) = GW(0x214) - 0x70;
    W(0x21d48) = GW(0x440);
    W(0x21d4c) = GW(0x444) - 0x70;
    W(0x21d60) = GW(0x430);
    W(0x21d64) = GW(0x434) - 0x70;
    B(0x21cf5) |= 8;

    for (i = 0; i < 0x19; i++) {
        u8 *o = p + 0x1d034 + i * 0x170;
        u8 k;
        INIT(o);
        k = target_021fb13c[i];
        target_021dee60(o, (s32)(s16)(k >= 3 ? -4 : 0), (s32)(s16)(0x48 - i * 6));
        target_0200aa2c(o + 0xc8, (s32)(s16)(k * 2 + 0xf8));
        target_02010eb0(p + 0x1cf5c, o);
    }
    H(0x1cf70) = 0x10;
    H(0x1cf72) = 0x54;
    target_0200ea20(p + 0x1cf5c, 1);
    B(0x1cf7c) |= 0x80;

    for (i = 0; i < 10; i++) {
        u8 *o = p + 0x1f4fc + i * 0x170;
        INIT(o);
        target_02010eb0(p + 0x1f424, o);
    }
    target_0200ea20(p + 0x1f424, 0);

    for (i = 0; i < 0xe; i++) {
        u8 *o = p + 0x1bb3c + i * 0x170;
        INIT(o);
        H(i * 0x170 + 0x1bb50) = 0;
        H(i * 0x170 + 0x1bb52) = (s16)(0x48 - i * 11);
        target_0200aa2c(o + 0xc8, (s32)(s16)(i + 0x53));
        target_02010eb0(p + 0x1ba64, o);
    }
    H(0x1ba78) = 0x10;
    H(0x1ba7a) = 0x54;
    target_0200ea20(p + 0x1ba64, 0);
    B(0x1ba84) |= 0x80;

    LOOP_ADD(0x20434, 0x170, 8, target_02208398, 0x2035c);
    for (i = 2; i <= 6; i++)
        B(i * 0x170 + 0x204f0) = (u8)(i - 2);
    target_0200ea20(p + 0x2035c, 0);

    LOOP_ADD(0x2108c, 0x170, 8, target_02208598, 0x20fb4);
    for (i = 2; i <= 6; i++)
        B(i * 0x170 + 0x21148) = (u8)(i - 2);
    target_0200ea20(p + 0x20fb4, 0);

    W(0x21258) = GW(0xe8);
    W(0x2125c) = GW(0xec) - 0x70;
    INIT(p + 0x21d9c);
    B(0x21dbc) |= 0x80;
    target_0200ea20(p + 0x21d9c, 0);
    INIT(p + 0x2207c);
    target_0200ea20(p + 0x2207c, 0);
    WP(0x220d4) = CAST(p);
    H(0x221e8) = 0x38;
    W(0x22120) = GW(0x1f8);
    W(0x22124) = GW(0x1fc) - 0x70;

    for (j = 0; j < 2; j++) {
        for (i = 0; i < 3; i++) {
            u8 *o = p + 0x221ec + j * 0x4a4 + i * 0x18c;
            INIT(o);
            target_0200aa2c(o + 0xc8, (s32)(s16)(i + 0x3b));
            o[0xdf] |= 1;
            if (j == 1)
                *(u16 *)(o + 0x164) |= 0xc00;
            target_02010eb0(p + 0x1ab2c, o);
        }
    }

    WP(0x22b8c) = CAST(p);
    B(0x22b55) |= 1;
    target_021de834(p + 0x234b4, W(0x24d0), W(0x24d4), 0, 0x41);
    WP(0x2350c) = CAST(p);
    W(0x2b730) = GW(0x1f0);
    W(0x2b734) = GW(0x1f4) - 0x70;
    W(0x2b738) = GW(0x1e8);
    W(0x2b73c) = GW(0x1ec) - 0x70;
    WP(0x2b71c) = target_021a2c50;
    W(0x2b720) = target_021a2bac;
    W(0x2b724) = target_021a2c48;
    H(0x2be8c) = 1;
    target_01ff82f0(p + 0x2be78, 0x18, 0x13);
    target_01ff8398(p + 0x2be78, 0);
    target_02016854(p + 0x2be6c, p + 0x2be78, 0x17, 2);
    target_020169b0(p + 0x2be6c, 3, 1, 0, 1, 0, 0);
    target_02016860(p + 0x2be6c);
    target_02038e58(p, target_0200c3cc(target_021a2760, 0x13006e), 1, 1);
    if (target_021a2c24 != 3) {
        target_02039814(p, target_0200c3cc(target_021a2760, 0x13006b));
    } else {
        target_02039548(p);
        target_0203984c(p);
        target_02039934(p);
        target_0200ea20(p + 0xacd4, 0);
        target_0200ee2c(p + 0xae44, 0);
        target_0200e360(p + 0xae44);
    }
    if (target_021ec084(p) != 0) {
        target_0203984c(p);
        target_02039934(p);
    }
    target_021f7fc0(p + 0x2cfb4, W(0x24d0), W(0x24d4), 0, 0x13e);
    W(0x304a0) = GW(0xd8);
    W(0x304a4) = GW(0xdc) - 0x70;
    W(0x304a8) = GW(0x1d0);
    W(0x304ac) = GW(0x1d4) - 0x70;
    W(0x304b0) = GW(0x1d8);
    W(0x304b4) = GW(0x1dc) - 0x70;
    W(0x304b8) = GW(0x1c8);
    W(0x304bc) = GW(0x1cc) - 0x70;
    target_020346e8(p + 0x2be4c, 0);
    {
        s32 v = target_021a2c40;
        if (v == -1)
            v = 0;
        W(0x2be50) = v;
        v = target_020c0b60;
        W(0x2be54) = (v != -1) ? v * 10 + 0x3c : 0x78;
    }
    target_02018318(p + 0x2bf78);

    target_02010eb0(p + 0x38, p + 0x529c);
    target_02010eb0(p + 0x38, p + 0x5d84);
    target_02010eb0(p + 0x38, p + 0x613c);
    target_02010eb0(p + 0x38, p + 0x21c0c);
    target_02010eb0(p + 0x38, p + 0x25ec);
    target_02010eb0(p + 0x38, p + 0x2ca4);
    target_02010eb0(p + 0x38, p + 0x3074);
    target_02010eb0(p + 0x38, p + 0x174e4);
    target_02010eb0(p + 0x38, p + 0xafb4);
    target_02010eb0(p + 0x38, p + 0x4a94);
    target_02010eb0(p + 0x38, p + 0x21cd4);
    target_02010eb0(p + 0x38, p + 0x1ba64);
    target_02010eb0(p + 0x38, p + 0x1cf5c);
    target_02010eb0(p + 0x38, p + 0x1f424);
    target_02010eb0(p + 0x38, p + 0x21d9c);
    target_02010eb0(p + 0x38, p + 0x19c);
    target_02010eb0(p + 0x38, p + 0x43fc);
    target_02010eb0(p + 0x38, p + 0x234b4);
    target_02010eb0(p + 0x38, p + 0x2035c);
    target_02010eb0(p + 0x38, p + 0x20fb4);
    target_02010eb0(p + 0x38, p + 0x2cfb4);
    target_02010eb0(p + 0x38, p + 0x1a3bc);
    target_02010eb0(p + 0x38, p + 0x1a774);
    target_02010eb0(p + 0x38, p + 0x1ab2c);
    target_02010eb0(p + 0x38, p + 0x2207c);
    target_02010eb0(p + 0x38, p + 0x23000);
    target_02010eb0(p + 0x38, p + 0xedc);
    target_02010eb0(p + 0x38, p + 0x22c10);
    target_02010eb0(p + 0x38, p + 0x22b34);
    target_02010eb0(p + 0x38, p + 0x23170);

    if (target_02046d6c(p + 0x23170) != 0) {
        u8 *o = p + 0x23000;
        target_02039d9c(p);
        target_02045e50(p + 0x22c10);
        WP(0x22c68) = CAST(p);
        INIT(o);
        VCALL(o, target_021fb158);
        target_0200ea20(o, 0);
        B(0x23018) = 1;
        target_02046ca8(p + 0x23170, W(0x24d0), W(0x24d4), 0, 0x3e);
        WP(0x231c8) = CAST(p);
        WP(0x23288) = p + 0x22b34;
        WP(0x2328c) = p + 0xedc;
        WP(0x23290) = p + 0x23000;
        WP(0x23294) = p + 0x22c10;
        WP(0x23284) = p + 0x19c;
        WP(0x23280) = p + 0x24fc;
        H(0x23248) = 0x300;
        W(0x23450) = GW(0x3a8);
        W(0x23454) = GW(0x3ac) - 0x70;
    }

    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x17, 1);
    target_020085c0(0x24, 0);
    target_021ea214(p);
    {
        u8 *q = target_020c94f4;
        *(s32 *)(q + 0x1fc) = 0;
        *(s32 *)(q + 0x200) = 0;
        *(s32 *)(q + 0x204) = 0;
        *(s32 *)(q + 0x208) = 0;
        *(s32 *)(q + 0x20c) = 0;
        *(s32 *)(q + 0x210) = 0;
        *(s32 *)(q + 0x214) = 0;
        *(s32 *)(q + 0x218) = 0;
        *(s32 *)(q + 0x21c) = 0x1f;
        q[0x220] = 0;
        *(s32 *)(q + 0x234) = 0x1f;
        q[0x238] = 0;
        *(s32 *)(q + 0x224) = 0x1f;
        q[0x228] = 1;
        *(s32 *)(q + 0x23c) = 3;
        *(s32 *)(q + 0x240) = 2;
    }
    target_02011cc8(p + 0x25ec, 0);
    target_02011cc8(p + 0x2ca4, 0);
    W(0x2b720) = target_021a2bac;
    W(0x2b724) = target_021a2c48;
    target_021dee6c(p + 0x234b4, p + 0x359c);
    target_021def24(p + 0x234b4);
    {
        u8 *b = target_021a2be8;
        b[0x34] = 0;
        target_0203753c(p + 0x5654, b + 0x1c);
    }
    target_021ea350(p);
    target_021ea7ec(p);
    target_021eaa44(p);
    target_021eac94(p);
    target_021eadfc(p);
    target_021eae58(p, 0);
    target_021eaeac(p, 0);
    target_021eaf00(p);
    target_021eaf3c(p);
    target_021eb444(p);
    target_021eb0cc(p);
    target_02012198(p + 0x22b34, 1, 0x10, 1, 1);
    W(0x22be8) = target_020bfc00[0];
    W(0x22bec) = target_020bfc00[1];
    target_0200604c(target_020ca010, 0x1d);
}
