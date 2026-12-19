/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitScene_021e1134 ov005_021e1134_usa_InitScene
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define FN(a) extern "C" u32 target_##a(...);
FN(01ff82f0)
FN(02001248) FN(0200136c) FN(0200274c) FN(02002840) FN(02003b50) FN(02003e9c) FN(02005f30) FN(
    0200604c) FN(02007f08) FN(020085c0) FN(020088e0) FN(02008ddc) FN(02008e20) FN(02009380)
    FN(02009770) FN(0200aa2c) FN(0200aff0) FN(0200b288) FN(0200b360) FN(0200c2e0) FN(0200d49c) FN(
        0200d78c) FN(0200d814) FN(0200ea20) FN(0200ef44) FN(0200f084) FN(0200f5a4) FN(0200f610)
        FN(0200f67c) FN(0200f790) FN(0200f7ac) FN(0200f7ec) FN(0200f828) FN(0200f858) FN(0200f888)
            FN(02010eb0) FN(020114b0) FN(020118bc) FN(02011960) FN(02035678) FN(0203734c) FN(
                02039948) FN(0203a888) FN(0203ac8c) FN(0203d88c) FN(0203f134) FN(02040a8c)
                FN(02040bd0) FN(02040c04) FN(02042af0) FN(02042b08) FN(02042b20) FN(02042b3c) FN(
                    02042b54) FN(02042b6c) FN(02042b98) FN(02042bc4) FN(02042bf4)
                    FN(02042c20) FN(02043688) FN(02043aa0) FN(
                        0208b098) FN(0209528c) FN(020ab40c) FN(020b18b4) FN(020b18dc)
                        FN(020b1ab8) FN(021e3ba4) FN(021e3bb0) FN(
                            021e3bd0) FN(021e3bf0) FN(021e3c0c) FN(021e3c24) FN(021e3c58)
                            FN(021fa520) FN(022017e8) FN(02201844) FN(
                                02201e48) FN(02202574) FN(022025a8) FN(02203820)

#define DA(a) extern "C" u8 target_##a[];
                                DA(020c94f4) DA(021a0b20) DA(021a0b34) DA(
                                    021a0b48) DA(021a0b5c) DA(021a0ad0) DA(021a0b0c) DA(021a0af8)
                                    DA(021a0ae4) DA(021a2760) DA(022082b4) DA(
                                        021a0a6c) DA(022082c0) DA(022082d0) DA(022082e0)
                                        DA(022082f0) DA(02208300) DA(02208310) DA(
                                            02208320) DA(02208330) DA(02208344) DA(02208354)
                                            DA(02208368) DA(02203aac) DA(0220837c) DA(02208384) DA(
                                                0220838c) DA(022039e4) DA(02203c18) DA(0220839c)
                                                DA(022083b0) DA(022083c4) DA(022083dc) DA(
                                                    022083f0) DA(02208408) DA(0220841c) DA(02208428)
                                                    DA(0220843c) DA(02203d00) DA(02206c38) DA(
                                                        02205fa0) DA(02206928) DA(02206cf8)
                                                        DA(02207070) DA(02204fa0) DA(02207c30) DA(
                                                            022069a8) DA(02206794) DA(022067d4)
                                                            DA(02206814) DA(02206a28) DA(02206db8)
                                                                DA(02207630) DA(02206854)
                                                                    DA(02206894) DA(02203a4a)
                                                                        DA(021a0a38) DA(020ca010)

#define T(a) target_##a
#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define SH(o) (*(s16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
#define PW(q, o) (*(u32 *)((u8 *)(q) + (o)))
#define PH(q, o) (*(u16 *)((u8 *)(q) + (o)))
#define PSH(q, o) (*(s16 *)((u8 *)(q) + (o)))
#define PB(q, o) (*(u8 *)((u8 *)(q) + (o)))
#define BASE (p != 0 ? p + 0x38 : (u8 *)0)
                                                                            typedef void (*VFn)(
                                                                                void *, void *,
                                                                                void *);
#define VCALL(q, a1)                                                                               \
    do {                                                                                           \
        u8 *vq_ = (u8 *)(q);                                                                       \
        (*(VFn *)(*(u8 **)vq_ + 0x38))(vq_, (void *)(a1), BASE);                                   \
    } while (0)
typedef void (*VFn2)(void *, u32);
#define VCALL4(o, vt)                                                                              \
    do {                                                                                           \
        (*(VFn2 *)(W(vt) + 4))(p + (o), 0);                                                        \
    } while (0)
#define PRIO(q, v) (PH(q, 0x164) = (u16)((PH(q, 0x164) & ~0xc00) | (v)))
#define FLAGS3(q)                                                                                  \
    do {                                                                                           \
        u8 *fq_ = (u8 *)(q);                                                                       \
        u8 fv_ = (u8)(PB(fq_, 0x20) | 0x80);                                                       \
        PB(fq_, 0x20) = fv_;                                                                       \
        fv_ = (u8)(fv_ & ~0x10);                                                                   \
        PB(fq_, 0x20) = fv_;                                                                       \
        PB(fq_, 0x20) = (u8)(fv_ & ~0x20);                                                         \
    } while (0)
#define T5(o) PW(T(02205fa0), o)
#define T4(o) PW(T(02204fa0), o)

extern "C" void InitScene_021e1134(u8 *p) {
    u8 buf[64];
    u8 color[4];
    int i, j, k;

    W(0x255c) = 0;
    T(021e3c58)(p);
    T(0209528c)(0);
    T(02035678)(p);
    {
        u8 *g = T(020c94f4);
        u32 a = PW(g, 0xc);
        u32 b = PW(g, 0x134);
        T(02003b50)();
        PW(g, 0xc) = a;
        PW(g, 0x134) = b;
        PW(g, 0x138) = 0x10;
        PW(g, 0x194) = 0;
        PW(g, 0x198) = 1;
        PW(g, 0x190) = 2;
        PW(g, 0x18c) = 3;
        PW(g, 0x13c) = 0;
        PW(g, 0x14c) = 1;
        PW(g, 0x15c) = 0;
        PW(g, 0x174) = 2;
        PW(g, 0x148) = 1;
        PW(g, 0x158) = 6;
        PW(g, 0x170) = 3;
        PW(g, 0x188) = 4;
        PW(g, 0x10) = 0x10;
        PW(g, 0x68) = 0;
        PW(g, 0x6c) = 1;
        PW(g, 0x70) = 2;
        PW(g, 0x64) = 3;
        PW(g, 0x14) = 0;
        PW(g, 0x24) = 2;
        PW(g, 0x34) = 2;
        PW(g, 0x4c) = 2;
        PW(g, 0x20) = 1;
        PW(g, 0x30) = 3;
        PW(g, 0x48) = 6;
        PW(g, 0x60) = 1;
        T(020085c0)(0x16, 0);
        PW(g, 0x48) = 5;
    }
    T(02003e9c)();
    T(02008ddc)(T(021a0b20), 1, 0);
    T(02008ddc)(T(021a0b34), 3, 0);
    T(02008ddc)(T(021a0b48), 3, 0);
    T(02008e20)(T(021a0b48), 0);
    T(02008ddc)(T(021a0b5c), 2, 0);
    PB(T(021a0ad0), 0x60) = 1;
    PB(T(021a0ad0), 0x74) = 1;
    PB(T(021a0ad0), 0x88) = 1;
    PB(T(021a0ad0), 0x9c) = 1;
    T(02008ddc)(T(021a0ad0), 1, 0);
    T(02008ddc)(T(021a0b0c), 2, 0);
    T(02008ddc)(T(021a0af8), 2, 0);
    T(02008ddc)(T(021a0ae4), 2, 0);
    PB(T(021a0ad0), 0x10) = 1;
    PB(T(021a0ad0), 0x4c) = 1;
    PB(T(021a0ad0), 0x38) = 1;
    PB(T(021a0ad0), 0x24) = 1;
    T(0200c2e0)(T(021a2760), 7);
    T(0200136c)(T(022082b4));
    T(02007f08)(T(021a0a6c), 0x28, T(022082c0), 0);
    T(02007f08)(T(021a0a6c), 0x18, T(022082d0), 0);
    T(02007f08)(T(021a0a6c), 0x24, T(022082e0), 0);
    T(02007f08)(T(021a0a6c), 0x14, T(022082f0), 0);
    T(020088e0)(0x24, T(02208300), 0, 1);
    T(020088e0)(0x27, T(02208300), 0, 1);
    T(020088e0)(0x14, T(02208310), 0, 1);
    T(020088e0)(0x15, T(02208320), 0, 1);
    T(020088e0)(0x16, T(02208330), 0, 1);
    T(0200aff0)(0x20, T(02208344), 0, 1);
    T(0200aff0)(0x10, T(02208354), 0, 1);
    T(0200aff0)(0x10, T(02208368), 0x18800, 1);

    T(021e3bf0)(buf);
    T(020b18dc)(buf, 0x20);
    {
        u8 c5d = color[1];
        u8 c5f = color[3];
        u8 c5e = color[2];
        u8 c5c = color[0];
        for (i = 0; i < 6; i++) {
            u32 *slot = (u32 *)(p + i * 16 + 0x24c8);
            u32 *slot2;
            const char *s;
            u32 r, len;
            if (*slot != 0) {
                T(0200274c)(*slot);
                *slot = 0;
            }
            s = *(const char **)(T(02203aac) + i * 8);
            r = T(02203820)(buf);
            len = T(020ab40c)(s);
            T(020b1ab8)(buf, 0, r, s, s + len, c5f);
            r = T(02203820)(buf);
            len = T(020ab40c)(T(0220837c));
            T(020b1ab8)(buf, r, 0, T(0220837c), T(0220837c) + len, c5e);
            r = T(021e3c0c)(buf);
            *slot = T(0200b288)(p + 0x24d0 + i * 16, r, 0);
            slot2 = (u32 *)(p + i * 16 + 0x24cc);
            if (*slot2 != 0) {
                T(0200274c)(*slot2);
                *slot2 = 0;
            }
            r = T(02203820)(buf);
            len = T(020ab40c)(s);
            T(020b1ab8)(buf, 0, r, s, s + len, c5d);
            r = T(02203820)(buf);
            len = T(020ab40c)(T(02208384));
            T(020b1ab8)(buf, r, 0, T(02208384), T(02208384) + len, c5c);
            r = T(021e3c0c)(buf);
            *slot2 = T(0200b360)(p + 0x24d4 + i * 16, r, 0);
        }
    }
    T(020b18b4)(buf);

    W(0x252c) = 0;
    W(0x2528) = T(02001248)(T(0220838c), 0, p + 0x252c);
    for (i = 0; i < 4; i++)
        T(02009380)(p + 0x2887c + i * 0x14, ((u32 *)T(022039e4))[i], 0, 0);
    B(0x288a0) = 1;
    T(02009770)(p + 0x28890, 3, 6, 0xd37e, 0x1a, 5);
    for (i = 0; i < 0x1a; i++)
        T(02009380)(p + 0x288cc + i * 0x14, ((u32 *)T(02203c18))[i], 0, 0);
    T(02009770)(p + 0x28a5c, 5, 8, 0xd3c0, 0x11, 2);
    T(02009380)(p + 0x28ad4, T(0220839c), 0, 0);
    T(02009380)(p + 0x28ae8, T(022083b0), 0, 0);
    T(02009380)(p + 0x28afc, T(022083c4), 0, 0);
    T(02009380)(p + 0x28b10, T(022083dc), 0, 0);
    T(02009380)(p + 0x28b24, T(022083f0), 0, 0);
    T(02009380)(p + 0x28b38, T(02208408), 0, 0);
    T(0200136c)(T(0220841c));
    T(02009380)(p + 0x28b4c, T(02208428), 0, 0);
    T(02009380)(p + 0x28b60, T(0220843c), 0, 0);
    T(02008ddc)(p + 0x28b74, 2, 0);
    B(0x28b84) = 1;
    T(0200136c)(T(022082b4));

    T(02040a8c)(p + 0x22bdc, 0x25, 1, 0);
    W(0x22e8c) = (u32)BASE;
    T(02040bd0)(p + 0x22bdc);
    T(02040c04)(p + 0x22bdc);
    T(020114b0)(p + 0x22bdc, p + 0x22e98, T(02203d00), 0x24, BASE, W(0x24d0), W(0x24d4), 0);
    B(0x22bfc) |= 0x80;
    for (i = 0; i < 0x24; i++) {
        u8 *q = p + 0x22e98 + i * 0x170;
        PB(q, 0x20) = (u8)((PB(q, 0x20) | 0x80) & ~0x20);
    }
    T(02042af0)(p + 0x22bdc, p + 0x22e98);
    T(02042b08)(p + 0x22bdc, p + 0x23008);
    T(02042b20)(p + 0x22bdc, p + 0x23178);
    T(02042b3c)(p + 0x22bdc, p + 0x23458);
    T(02042b54)(p + 0x22bdc, p + 0x232e8);
    T(02042bc4)(p + 0x22bdc, p + 0x235c8, p + 0x23738, p + 0x238a8);
    for (i = 0; i < 0xf; i++)
        T(02042b6c)(p + 0x22bdc, i, p + 0x22e98 + (i + 8) * 0x170);
    for (i = 0; i < 6; i++)
        T(02042b98)(p + 0x22bdc, i, p + 0x22e98 + (i + 0x17) * 0x170);
    for (i = 0; i < 6; i++)
        T(02042bf4)(p + 0x22bdc, i, p + 0x22e98 + (i + 0x1d) * 0x170);
    T(02042c20)(p + 0x22bdc, p + 0x260e8);
    H(0x22c14) = 0x100;
    T(0200136c)(T(022082b4));
    T(02201e48)(p, 0, 1, 0);
    for (i = 0; i < 7; i++)
        T(022017e8)(p, 0, p + 0x27dc + i * 0x170, p + 0x2704);

    H(0x2960) = 0x40;
    H(0x2962) = 0x12;
    T(0200aa2c)(p + 0x294c + 0xc8, 0x2b);
    H(0x27f0) = 0xf4;
    H(0x27f2) = 0xc;
    T(0200aa2c)(p + 0x27dc + 0xc8, 0x26);
    T(0200f828)(p + 0x27dc, 0x30);
    H(0x2ad0) = 0x20;
    H(0x2ad2) = 0xbc;
    T(0200aa2c)(p + 0x2abc + 0xc8, 0x2f);
    H(0x2c40) = 0xda;
    H(0x2c42) = 0x94;
    T(0200aa2c)(p + 0x2c2c + 0xc8, 0x32);
    T(0200ef44)(p + 0x2c2c, 0x1da, 0x94);
    T(0200f084)(p + 0x2c2c, 0xda, 0x94, 0xc, 4);
    H(0x2db0) = 0xb3;
    H(0x2db2) = 0x12;
    T(0200ea20)(p + 0x2d9c, 0);
    T(0200aa2c)(p + 0x2f0c + 0xc8, 0x36);
    T(0200ea20)(p + 0x2f0c, 0);
    T(0200aa2c)(p + 0x307c + 0xc8, 0xcd);
    T(0200ea20)(p + 0x307c, 0);
    H(0x3092) = 0x4c;
    B(0x2724) |= 0x80;
    B(0x2724) &= ~0x20;
    T(020114b0)(p + 0x31ec, p + 0x32c4, T(02206c38), 3, BASE, W(0x24d0), W(0x24d4), 0);
    T(021fa520)(p, 0);
    T(0200ea20)(p + 0x31ec, 0);
    T(0200f7ec)(p + 0x31ec, 0xc0);
    W(0x3244) = (u32)BASE;
    W(0x3248) = T5(0x290);
    W(0x324c) = T5(0x294) - 0x70;
    B(0x320c) |= 0x80;
    T(020114b0)(p + 0x3714, p + 0x37ec, T(02206928), 2, BASE, W(0x24d0), W(0x24d4), 0);
    {
        s16 x = 0x13, y = 0x46;
        for (i = 0; i < 4; i++) {
            u8 *q = p + 0x3acc + i * 0x170;
            if (i == 2) {
                y = (s16)(y + 0xc);
                x = 0x20;
            }
            T(022017e8)(p, 0, q, p + 0x3714);
            PSH(q, 0x14) = x;
            PSH(q, 0x16) = y;
            x = (s16)(x - 9);
        }
    }
    {
        s16 x = 0x24;
        for (i = 0; i < 3; i++) {
            u8 *q = p + 0x408c + i * 0x170;
            T(022017e8)(p, 0, q, p + 0x3714);
            PSH(q, 0x14) = x;
            PSH(q, 0x16) = 0x42;
            T(0200ea20)(q, 0);
            x = (s16)(x - 0xc);
        }
    }
    T(0200ea20)(p + 0x3714, 0);
    T(0200f67c)(p + 0x3714, 0x40);
    B(0x3734) |= 0x80;
    for (i = 0; i < 3; i++) {
        u8 *q = p + 0x45b4 + i * 0x170;
        T(022017e8)(p, i == 2 ? 2 : 1, q, p + 0x44dc);
        VCALL(q, T(02206cf8) + i * 0x40);
        T(0200ea20)(q, 0);
        H(0x4720 + i * 0x170) = 0x18;
    }
    H(0x4718) = (u16)((H(0x4718) & ~0xc00) | 0x800);
    T(0200f5a4)(p + 0x4724, 0x20);
    T(0200ea20)(p + 0x4724, 0);
    T(0200f5a4)(p + 0x4894, 0x20);
    T(0200ea20)(p + 0x4894, 0);
    for (i = 0; i < 0x17; i++) {
        u8 *q = p + 0x4adc + i * 0x170;
        T(022017e8)(p, i < 0xf ? 1 : 2, q, p + 0x4a04);
        VCALL(q, T(02207070) + i * 0x40);
        W(0x4b48 + i * 0x170) = T4(0x808);
        W(0x4b4c + i * 0x170) = T4(0x80c) - 0x70;
    }
    {
        u8 *q = p + 0x4adc;
        T(0200f888)(q, 0x30);
        T(0200f888)(q + 0x170, 0x30);
        T(0200f828)(q + 0x2e0, 0x30);
        T(0200f828)(q + 0x450, 0x30);
        T(0200f828)(q + 0x5c0, 0x30);
        T(0200f610)(q + 0x730, 0x30);
        T(0200f610)(q + 0x8a0, 0x30);
        T(0200f610)(q + 0xa10, 0x30);
        T(0200f610)(q + 0xb80, 0x30);
        T(0200f610)(q + 0xe60, 0x30);
        T(0200f610)(q + 0xcf0, 0x30);
        T(0200f828)(q + 0xfd0, 0x30);
        T(0200f858)(q + 0x1140, 0x30);
        T(0200f888)(q + 0x1590, 0x30);
        T(0200f858)(q + 0x1700, 0x30);
        T(0200f858)(q + 0x1870, 0x30);
        T(0200f828)(q + 0x19e0, 0x30);
        T(0200f858)(q + 0x1b50, 0x30);
        T(0200f828)(q + 0x1fa0, 0x30);
        T(0200f828)(q + 0x12b0, 0x30);
        T(0200f828)(q + 0x1cc0, 0x30);
        T(0200f888)(q + 0x1420, 0x30);
        T(0200f888)(q + 0x1e30, 0x30);
    }
    W(0x28dbc) = T4(0x2d0);
    W(0x28dc0) = T4(0x2d4);
    W(0x28df4) = T5(0x278);
    W(0x28df8) = T5(0x27c);
    W(0x28dc4) = T5(0x270);
    W(0x28dc8) = T5(0x274);
    W(0x28dfc) = T5(0x268);
    W(0x28e00) = T5(0x26c);
    W(0x28d54) = T5(0x260);
    W(0x28d58) = T5(0x264);

    for (j = 0; j < 3; j++) {
        for (k = 0; k < 2; k++) {
            u8 *e = T(02207c30) + ((j + 0xe) + k * 3) * 0x40;
            u8 *q = p + 0x1099c + j * 0x2e8 + k * 0x174;
            T(020118bc)(q, W(0x2520), 0, 0x310);
            PSH(q, 0x14) = PSH(e, 2);
            PSH(q, 0x16) = (s16)(PSH(e, 4) + 5);
            T(0200ea20)(q, 0);
            PRIO(q, 0x400);
            T(02010eb0)(p + 0x6d9c, q);
            q = p + 0x11254 + j * 0x2e0 + k * 0x170;
            T(022017e8)(p, 1, q, p + 0x6d9c);
            T(0200aa2c)(q + 0xc8, 0x8f);
            PSH(q, 0x14) = PSH(e, 2);
            PSH(q, 0x16) = PSH(e, 4);
            T(0200ea20)(q, 0);
            PRIO(q, 0x400);
        }
    }
    for (i = 0; i < 0x1a; i++) {
        u8 *q = p + 0x6e74 + i * 0x170;
        T(022017e8)(p, 1, q, 0);
        VCALL(q, T(02207c30) + i * 0x40);
        T(0200ea20)(q, 0);
    }
    T(0200ea20)(p + 0x6e74, 1);
    for (i = 1; i < 0xd; i++)
        T(02010eb0)(p + 0x6cc4, p + 0x6e74 + i * 0x170);
    for (i = 0xd; i < 0x1a; i++)
        T(02010eb0)(p + 0x6d9c, p + 0x6e74 + i * 0x170);
    for (i = 0xe; i <= 0x19; i++)
        PRIO(p + 0x6e74 + i * 0x170, 0x400);
    T(02010eb0)(p + 0x6bec, p + 0x6e74);
    T(0200f7ac)(p + 0x6bec, 0xc0);
    T(0200f7ac)(p + 0x6cc4, 0xc0);
    T(0200f790)(p + 0x6d9c, 0x100);
    W(0x6d1c) = (u32)BASE;
    W(0x6d20) = T5(0x258);
    W(0x6d24) = T5(0x25c) - 0x70;
    W(0x6d70) = T5(0x250);
    W(0x6d74) = T5(0x254) - 0x70;
    W(0x6df4) = (u32)BASE;
    W(0x6df8) = T5(0x248);
    W(0x6dfc) = T5(0x24c) - 0x70;
    W(0x6e48) = T4(0x7e8);
    W(0x6e4c) = T4(0x7ec) - 0x70;
    for (i = 0; i < 4; i++) {
        u8 *q = p + 0x94ac + i * 0x170;
        T(022017e8)(p, 1, q, p + 0x93d4);
        VCALL(q, T(022069a8) + (i == 3 ? 1 : 0) * 0x40);
        T(0200ea20)(q, 1);
        PSH(q, 0x16) = (s16)(PSH(q, 0x16) + (s16)(i * 0x14));
        PB(q, 0x20) |= 0x80;
        PRIO(q, 0x400);
    }
    W(0x9968) = T5(0x238);
    W(0x996c) = T5(0x23c) - 0x70;
    T(0200ea20)(p + 0x93d4, 0);
    T(02010eb0)(p + 0x6cc4, p + 0x93d4);

    for (i = 0; i < 5; i++) {
        u8 *q = p + 0x9b44 + i * 0x170;
        u8 *q2;
        s16 y;
        T(022017e8)(p, 1, q, p + 0x9a6c);
        VCALL(q, T(02206794));
        T(0200ea20)(q, 1);
        PSH(q, 0x16) = (s16)(PSH(q, 0x16) + (s16)(i * 16));
        PRIO(q, 0x400);
        y = PSH(q, 0x16);
        q2 = p + 0xa274 + i * 0x170;
        T(022017e8)(p, 1, q2, p + 0x9a6c);
        T(0200aa2c)(q2 + 0xc8, 0x9d);
        PH(q2, 0x16c) = 0x18;
        T(0200ea20)(q2, 1);
        PSH(q2, 0x14) = 0;
        PSH(q2, 0x16) = y;
        FLAGS3(q2);
        for (k = 0; k < 2; k++) {
            u8 *r = p + 0xa9a4 + i * 0x2e0 + k * 0x170;
            T(022017e8)(p, 1, r, p + 0x9a6c);
            T(0200aa2c)(r + 0xc8, 0x22);
            PH(r, 0x16c) = 0x18;
            T(0200ea20)(r, 1);
            T(021e3ba4)(r, 0, y);
            FLAGS3(r);
        }
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 2; k++) {
                s16 x = (s16)(k * (j == 0 ? 0xd : 0xb) + 0x90);
                u8 *r;
                if (j >= 1)
                    x = (s16)(x + 0x1b);
                if (j >= 2)
                    x = (s16)(x + 0x1a);
                r = p + 0xb804 + i * 0x8a0 + j * 0x2e0 + k * 0x170;
                T(022017e8)(p, 1, r, p + 0x9a6c);
                T(0200aa2c)(r + 0xc8, (s16)(j + 0xa1));
                PH(r, 0x16c) = 0x18;
                T(0200ea20)(r, 1);
                T(021e3ba4)(r, x, y);
                FLAGS3(r);
            }
        }
    }
    T(0200ea20)(p + 0x9a6c, 0);
    T(02010eb0)(p + 0x6cc4, p + 0x9a6c);

    for (i = 0; i < 10; i++) {
        u8 *q = p + 0xe3fc + i * 0x170;
        s16 d = (s16)(i * 0x13);
        T(022017e8)(p, 1, q, p + 0xe324);
        VCALL(q, T(022067d4));
        T(0200ea20)(q, 1);
        PSH(q, 0x14) = (s16)(PSH(q, 0x14) + d);
        q = p + 0xf25c + i * 0x170;
        T(022017e8)(p, 1, q, p + 0xe324);
        VCALL(q, T(02206814));
        T(0200ea20)(q, 1);
        PB(q, 0x20) |= 0x80;
        PSH(q, 0x14) = (s16)(PSH(q, 0x14) + d);
        T(02011960)(q, 0, i);
    }
    T(0200ea20)(p + 0xe324, 0);
    T(02010eb0)(p + 0x6cc4, p + 0xe324);
    for (i = 0; i < 2; i++) {
        u8 *q = p + 0x10194 + i * 0x170;
        T(022017e8)(p, 1, q, p + 0x100bc);
        VCALL(q, T(02206a28) + i * 0x40);
        T(0200ea20)(q, 0);
        PRIO(q, 0x400);
    }
    for (i = 0; i < 3; i++) {
        u8 *q = p + 0x1054c + i * 0x170;
        T(022017e8)(p, 1, q, p + 0x10474);
        VCALL(q, T(02206db8) + i * 0x40);
        T(0200ea20)(q, 1);
    }
    T(0200ea20)(p + 0x10474, 0);
    for (i = 0; i < 0x18; i++) {
        u8 *q = p + 0x11bcc + i * 0x170;
        T(022017e8)(p, 2, q, p + 0x11af4);
        VCALL(q, T(02207630) + i * 0x40);
    }
    H(0x12a20) = (u16)((H(0x12a20) & ~0xc00) | 0x400);
    T(0200ea20)(p + 0x11af4, 0);
    T(02010eb0)(p + 0x11af4, p + 0x13e4c);
    T(0200ea20)(p + 0x13e4c, 0);
    FLAGS3(p + 0x13e4c);
    for (j = 0; j < 2; j++)
        for (k = 0; k < 2; k++)
            T(022017e8)(p, 2, p + 0x13f24 + j * 0x2e0 + k * 0x170, p + 0x13e4c);
    for (i = 0; i < 8; i++) {
        u8 *q = p + 0x14694 + i * 0x170;
        T(022017e8)(p, 2, q, p + 0x144e4);
        VCALL(q, T(02206854));
        q = p + 0x15214 + i * 0x174;
        T(020118bc)(q, W(0x2520), 0, 0x310);
        PRIO(q, 0x800);
        PB(q, 0x20) &= ~0x10;
        PB(q, 0x20) &= ~0x20;
        T(02010eb0)(p + 0x145bc, q);
        q = p + 0x15db4 + i * 0x170;
        T(022017e8)(p, 2, q, p + 0x145bc);
        T(0200aa2c)(q + 0xc8, 0x58);
        q = p + 0x16934 + i * 0x170;
        T(022017e8)(p, 3, q, p + 0x145bc);
        T(0200aa2c)(q + 0xc8, 0);
    }
    T(0200ea20)(p + 0x144e4, 0);
    T(02010eb0)(p + 0x144e4, p + 0x145bc);
    FLAGS3(p + 0x145bc);
    for (i = 0; i < 2; i++) {
        s32 x = i * 0x28 + 0xc7;
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                u8 *q = p + 0x1758c + i * 0x5c0 + j * 0x2e0 + k * 0x170;
                T(022017e8)(p, 2, q, p + 0x174b4);
                T(0200aa2c)(q + 0xc8, 0x22);
                PH(q, 0x14) = (u16)(x - k * 5);
                PH(q, 0x16) = 0x31;
            }
            x -= 0x12;
        }
    }
    T(0200ea20)(p + 0x174b4, 0);
    FLAGS3(p + 0x174b4);
    T(022017e8)(p, 2, p + 0x1810c, 0);
    T(0200ea20)(p + 0x1810c, 0);
    B(0x1812c) |= 0x80;
    T(022017e8)(p, 4, p + 0x18354, p + 0x1827c);
    T(0200aa2c)(p + 0x18354 + 0xc8, 0);
    H(0x18368) = 0x3c;
    H(0x1836a) = 0x42;
    T(022017e8)(p, 3, p + 0x184c4, p + 0x1827c);
    T(0200aa2c)(p + 0x184c4 + 0xc8, 0);
    H(0x18628) = (u16)((H(0x18628) & ~0x3ff) | 0x1c5);
    H(0x184d8) = 0xa0;
    H(0x184da) = 0x38;
    T(0200ea20)(p + 0x1827c, 0);
    B(0x1829c) |= 0x80;
    for (i = 0; i < 3; i++) {
        s16 y = (s16)(i * 17 + 0x4a);
        u8 *q = p + 0x187e4 + i * 0x170;
        T(022017e8)(p, 2, q, p + 0x1870c);
        VCALL(q, T(02206894));
        PH(q, 0x14) = 0x69;
        PSH(q, 0x16) = y;
        q = p + 0x18c34 + i * 0x170;
        T(022017e8)(p, 2, q, p + 0x1870c);
        T(0200aa2c)(q + 0xc8, (s16)(i + 0x54));
        PH(q, 0x14) = 0x69;
        PSH(q, 0x16) = y;
    }
    T(022017e8)(p, 2, p + 0x19084, p + 0x1870c);
    T(0200aa2c)(p + 0x19084 + 0xc8, 0x5d);
    H(0x19098) = 0xb5;
    H(0x1909a) = 0x5c;
    W(0x19178) = 0;
    T(0200ea20)(p + 0x1870c, 0);
    T(02010eb0)(p + 0x18634, p + 0x1870c);
    T(0200ea20)(p + 0x18634, 0);
    T(0203d88c)(p + 0x191f4, W(0x2520), W(0x2524), 0x310);
    W(0x1924c) = (u32)BASE;
    T(0203f134)(p + 0x191f4, 0, 0, 0, p + 0x28afc, 0, 1, 0);
    T(0200ea20)(p + 0x191f4, 0);
    {
        u32 o = T(02002840)(0xb64c);
        if (o != 0)
            o = T(0203a888)(o);
        T(021e3c24)(p + 0x22bd8, o);
    }
    T(0203ac8c)(W(0x22bd8), 0x280, 9, 0x58, 0x38);
    {
        u8 *q = (u8 *)W(0x22bd8) + 0xac30;
        T(020118bc)(q, W(0x24e0), W(0x24e4), 0);
        T(021e3bb0)(W(0x22bd8), 0x3b);
        PH(q, 0x14) = 0xe0;
        PH(q, 0x16) = 0xb1;
        PH(q, 0x1a) = 0x1d;
        PH(q, 0x1c) = 0x10;
        q = (u8 *)W(0x22bd8) + 0xada0;
        T(020118bc)(q, W(0x24e0), W(0x24e4), 0);
        T(021e3bd0)(W(0x22bd8), 0x37);
        PH(q, 0x14) = 0x20;
        PH(q, 0x16) = 0xb1;
        PH(q, 0x1a) = 0x1d;
        PH(q, 0x1c) = 0x10;
    }
    PW(W(0x22bd8), 0x58) = (u32)BASE;
    T(0200ea20)(W(0x22bd8), 0);
    PB(W(0x22bd8), 0xb626) = 0;
    T(02010eb0)(p + 0x6bec, W(0x22bd8));
    {
        u8 *q = p + 0x26258;
        T(022017e8)(p, 1, q, 0);
        T(0200aa2c)(q + 0xc8, 0x2f);
        PH(q, 0x14) = 0x80;
        PH(q, 0x16) = 0x68;
        T(0200ea20)(q, 0);
        PB(q, 0x20) = (u8)((PB(q, 0x20) & ~0x20) | 0x80);
        q = p + 0x263c8;
        T(022017e8)(p, 2, q, 0);
        T(0200aa2c)(q + 0xc8, 0x30);
        PH(q, 0x14) = 0x80;
        PH(q, 0x16) = 0x68;
        T(0200ea20)(q, 0);
        PB(q, 0x20) = (u8)((PB(q, 0x20) & ~0x20) | 0x80);
    }
    for (i = 0; i < 0xc; i++) {
        u8 *q = p + 0x26610 + i * 0x170;
        u8 *e = T(02203a4a) + i * 4;
        u8 f = e[0];
        s16 v = PSH(e, 2);
        T(022017e8)(p, f != 0 ? 2 : 1, q, p + 0x26538);
        T(0200aa2c)(q + 0xc8, v);
        PB(q, 0x20) = (u8)((PB(q, 0x20) & ~0x20) | 0x80);
    }
    for (i = 10; i < 0xc; i++) {
        u8 *q = p + 0x26610 + i * 0x170 + 0x24;
        T(0200d814)(q);
        T(0200d78c)(q, 0, -1, 0x28, 0, 0, 1);
        T(0200d78c)(q, 0x1a, -1, 0x28, 0, 4, 1);
        T(0200d78c)(q, 0x35, -1, 0x96, 0, 0, 0);
        T(0200d49c)(q);
    }
    for (i = 8; i < 10; i++) {
        u8 *q = p + 0x26610 + i * 0x170 + 0x24;
        T(0200d814)(q);
        T(0200d78c)(q, 0, -1, 0x28, 0, 0, 0);
        T(0200d78c)(q, 0x17, -1, 0x28, 0, 1, 1);
        T(0200d78c)(q, 0x1b, -1, 0, 0, 1, 1);
        T(0200d49c)(q);
    }
    T(0200ea20)(p + 0x26538, 0);
    {
        u8 *q = p + 0x27750;
        T(022017e8)(p, 1, q, 0);
        T(0200aa2c)(q + 0xc8, 0x2e);
        PH(q, 0x14) = 0x80;
        PH(q, 0x16) = 0x74;
        PW(q, 0x58) = (u32)BASE;
        T(0200ea20)(q, 0);
        q = p + 0x278e0;
        T(022017e8)(p, 2, q, 0);
        T(0200aa2c)(q + 0xc8, 0x2f);
        PH(q, 0x14) = 0x80;
        PH(q, 0x16) = 0x74;
        PW(q, 0x58) = (u32)BASE;
        T(0200ea20)(q, 0);
    }
    T(022017e8)(p, 1, p + 0x27ec0, p + 0x6cc4);
    T(022017e8)(p, 1, p + 0x28030, p + 0x6d9c);
    T(022017e8)(p, 2, p + 0x281a0, p + 0x11af4);
    T(022017e8)(p, 2, p + 0x28310, p + 0x18634);
    for (i = 0; i < 4; i++)
        T(02201844)(p, p + 0x27ec0 + i * 0x170);
    T(022025a8)(p, 0);
    T(02202574)(p);
    for (i = 0; i < 3; i++) {
        u8 *q = p + 0x27a70 + i * 0x170;
        T(022017e8)(p, 1, q, p + 0x6cc4);
        T(0200aa2c)(q + 0xc8, 0xa8);
        T(02201844)(p, q);
    }
    T(02039948)(p + 0x2abc);
    W(0x284d8) = (u32)BASE;
    B(0x284a0) |= 0x80;
    W(0x285a0) = (u32)BASE;
    W(0x285a4) = T5(0x230);
    W(0x285a8) = T5(0x234) - 0x70;
    B(0x28568) = (u8)((B(0x28568) | 0x80) & ~0x10);
    B(0x28630) = (u8)((B(0x28630) | 0x80) & ~0x10);
    W(0x28730) = (u32)BASE;
    W(0x28734) = T5(0x228);
    W(0x28738) = T5(0x22c) - 0x70;
    B(0x286f8) = (u8)((B(0x286f8) | 0x80) & ~0x10);
    W(0x287f8) = (u32)BASE;
    B(0x287c1) = (u8)((B(0x287c1) & ~1) | 1);
    B(0x287c0) |= 0x80;

    T(02010eb0)(p + 0x262c, p + 0x10474);
    T(02010eb0)(p + 0x262c, p + 0x22bdc);
    T(02010eb0)(p + 0x262c, p + 0x191f4);
    T(02010eb0)(p + 0x262c, p + 0x100bc);
    T(02010eb0)(p + 0x262c, p + 0x1827c);
    T(02010eb0)(p + 0x262c, p + 0x1810c);
    T(02010eb0)(p + 0x262c, p + 0x11af4);
    T(02010eb0)(p + 0x262c, p + 0x174b4);
    T(02010eb0)(p + 0x262c, p + 0x144e4);
    T(02010eb0)(p + 0x262c, p + 0x6d9c);
    T(02010eb0)(p + 0x262c, p + 0x6cc4);
    T(02010eb0)(p + 0x262c, p + 0x6bec);
    T(02010eb0)(p + 0x262c, p + 0x4a04);
    T(02010eb0)(p + 0x262c, p + 0x44dc);
    T(02010eb0)(p + 0x262c, p + 0x26538);
    T(02010eb0)(p + 0x262c, p + 0x263c8);
    T(02010eb0)(p + 0x262c, p + 0x26258);
    T(02010eb0)(p + 0x262c, p + 0x278e0);
    T(02010eb0)(p + 0x262c, p + 0x27750);
    T(02010eb0)(p + 0x262c, p + 0x28548);
    T(02010eb0)(p + 0x262c, p + 0x286d8);
    T(02010eb0)(p + 0x262c, p + 0x3714);
    T(02010eb0)(p + 0x262c, p + 0x31ec);
    T(02010eb0)(p + 0x262c, p + 0x2704);
    T(02010eb0)(p + 0x38, p + 0x28480);
    T(02010eb0)(p + 0x38, p + 0x262c);
    T(02010eb0)(p + 0x38, p + 0x19c);
    T(02010eb0)(p + 0x38, p + 0x18634);
    T(02010eb0)(p + 0x38, p + 0x287a0);

    T(02043688)(p + 0x23e8);
    T(02043aa0)(p + 0x23e8, 0x18);
    T(01ff82f0)(p + 0x28b88, 0x1a, 5);
    T(0208b098)(p + 0x28bb0, W(0x28b8c), 0x1a, 5, 4);
    T(0203734c)(p + 0x28bc8, p + 0x28bb0, T(021a0a38), 0, 0);
    VCALL4(0x28bb0, 0x28bc4);
    T(01ff82f0)(p + 0x28bd8, 0x20, 0x14);
    T(0208b098)(p + 0x28c00, W(0x28bdc), 0x20, 0x14, 4);
    T(0203734c)(p + 0x28c18, p + 0x28c00, T(021a0a38), 0, 2);
    VCALL4(0x28c00, 0x28c14);
    T(01ff82f0)(p + 0x28c28, 0x10, 2);
    T(0208b098)(p + 0x28c50, W(0x28c2c), 0x10, 2, 4);
    T(0203734c)(p + 0x28c68, p + 0x28c50, T(021a0a38), 0, 2);
    VCALL4(0x28c50, 0x28c64);
    T(01ff82f0)(p + 0x28c78, 0x11, 2);
    T(0208b098)(p + 0x28ca0, W(0x28c7c), 0x11, 2, 4);
    T(0203734c)(p + 0x28cb8, p + 0x28ca0, T(021a0a38), 0, 0);
    VCALL4(0x28ca0, 0x28cb4);
    T(0200136c)(T(022082b4));
    T(0200604c)(T(020ca010), 0x12);
    T(02005f30)(T(020ca010), 0x15f);
    B(0x2530) = 1;
    for (i = 0; i < 8; i++)
        PB(T(021a0ad0), i * 0x14 + 0x10) = 1;
}
