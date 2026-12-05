/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov017). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" void target_021f88f8(...);
extern "C" void target_02035678(...);
extern "C" void target_0200c2e0(...);
extern "C" s32 target_0200c3cc(...);
extern "C" void target_02003b50(...);
extern "C" void target_02003e9c(...);
extern "C" void target_0200136c(...);
extern "C" void target_02008ddc(...);
extern "C" void target_02009380(...);
extern "C" void target_02007f08(...);
extern "C" void target_020088e0(...);
extern "C" void target_0200aff0(...);
extern "C" void target_02008e20(...);
extern "C" void target_0200274c(...);
extern "C" s32 target_0200b288(...);
extern "C" s32 target_0200b360(...);
extern "C" void target_01ff8540(...);
extern "C" void target_020085c0(...);
extern "C" void target_020114b0(...);
extern "C" void target_0200f558(...);
extern "C" void target_0200f5e0(...);
extern "C" void target_0200f610(...);
extern "C" void target_0200f67c(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02010eb0(...);
extern "C" void target_020118bc(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200d814(...);
extern "C" void target_0200d75c(...);
extern "C" void target_02011960(...);
extern "C" s32 target_02046d6c(...);
extern "C" void target_02039d9c(...);
extern "C" void target_02045e50(...);
extern "C" void target_02046ca8(...);
extern "C" void target_0203ac8c(...);
extern "C" void target_02038de4(...);
extern "C" void target_01ff82f0(...);
extern "C" s32 target_02031490(...);
extern "C" void target_01ff8bc4(...);
extern "C" void target_02016854(...);
extern "C" void target_02037518(...);
extern "C" void target_021fdc98(...);
extern "C" void target_021ff690(...);
extern "C" void target_0203b330(...);
extern "C" s32 target_02030f94(...);
extern "C" void target_0203b390(...);
extern "C" void target_021fbd7c(...);
extern "C" void target_0200e47c(...);
extern "C" void target_021f8a0c(...);
extern "C" void target_021fe5a8(...);
extern "C" void target_0200e360(...);
extern "C" void target_02038dd0(...);
extern "C" void target_0200ee5c(...);
extern "C" void target_02012198(...);
extern "C" s32 target_020ab570(...);
extern "C" void target_0200604c(...);
extern "C" s32 target_02039dbc(...);
extern "C" void target_02005f30(...);

extern "C" u8 target_021a2760[];
extern "C" u8 target_020c94f4[];
extern "C" s32 target_021a2c24;
extern "C" s32 target_021a2c64;
extern "C" s32 target_021a2c68;
extern "C" u8 *target_021cb850;
extern "C" u8 target_02206ca4[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_02206cb0[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_02206cc0[];
extern "C" u8 target_02206ccc[];
extern "C" u8 target_02206cd8[];
extern "C" u8 target_02206ce8[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_02206cf8[];
extern "C" u8 target_02206d04[];
extern "C" u8 target_02206d10[];
extern "C" u8 target_02206d1c[];
extern "C" u8 target_02206d30[];
extern "C" u8 target_02206d48[];
extern "C" u8 target_02206d5c[];
extern "C" u8 target_02206d70[];
extern "C" u8 target_02206d84[];
extern "C" u8 target_02206d98[];
extern "C" u8 target_02205da4[];
extern "C" u8 target_02206424[];
extern "C" u8 target_02206024[];
extern "C" u8 target_02205be4[];
extern "C" u8 target_0220128c[];
extern "C" u8 target_0220154c[];
extern "C" u8 target_022010cc[];
extern "C" u8 target_0220118c[];
extern "C" u8 target_0220120c[];
extern "C" u8 target_0220134c[];
extern "C" u8 target_0220144c[];
extern "C" u8 target_0220110c[];
extern "C" u8 target_02205524[];
extern "C" u8 target_0220114c[];
extern "C" u8 target_020bfc00[];
extern "C" u8 target_020ca010[];

#define P(o) (s + (o))
#define W(o) (*(s32 *)(s + (o)))
#define H(o) (*(u16 *)(s + (o)))
#define B(o) (*(u8 *)(s + (o)))
#define GW(g, o) (*(s32 *)((g) + (o)))
#define SUB38 (s != 0 ? s + 0x38 : (u8 *)0)
#define RES0 W(0x24d0)
#define RES1 W(0x24d4)
#define LOAD_ANIM(a, b, c, d) target_020114b0(P(a), P(b), c, d, SUB38, RES0, RES1, 0)
#define VCALL(obj, off) (*(VFn *)(*(u8 **)(obj) + (off)))

extern "C" void ov017_021f76dc_usa_Function(u8 *s)
{
    u8 *g;
    s32 i;
    s32 j;
    s32 flag;
    s32 r;

    target_021f88f8(s);
    target_02035678(s);
    target_0200c2e0(target_021a2760, 0x10);
    target_0200c2e0(target_021a2760, 0x11);
    target_0200c2e0(target_021a2760, 0xe);
    target_0200c2e0(target_021a2760, 0xf);
    target_02003b50(target_020c94f4);
    g = target_020c94f4;
    GW(g, 0x130) = 0;
    GW(g, 0x138) = 0x1b;
    GW(g, 0x190) = 1;
    GW(g, 0x14c) = 1;
    GW(g, 0x158) = 4;
    GW(g, 0x188) = 5;
    if (target_021a2c24 == 1) {
        GW(g, 0x138) = 0x1b & ~2;
    }
    target_02003e9c(target_020c94f4);
    target_0200136c(target_02206ca4);
    target_02008ddc(target_021a0af8, 1, 0);
    target_02009380(P(0x2654), target_02206cb0, 0, 0);
    target_02007f08(target_021a0a6c, 0x34, target_02206cc0, 0);
    target_02007f08(target_021a0a6c, 0x38, target_02206ccc, 0);
    target_020088e0(0x34, target_02206cd8, 0, 1);
    target_0200aff0(0x30, target_02206ce8, 0, 1);
    for (i = 0; i < 8; i++) {
        target_021a0ad0[0x10 + i * 0x14] = 1;
    }
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02008e20(target_021a0b5c, 0);
    if (W(0x24c8) != 0) {
        target_0200274c(W(0x24c8));
        W(0x24c8) = 0;
    }
    if (W(0x24cc) != 0) {
        target_0200274c(W(0x24cc));
        W(0x24cc) = 0;
    }
    W(0x24c8) = target_0200b288(P(0x24d0), target_02206cf8, 1);
    W(0x24cc) = target_0200b360(P(0x24d4), target_02206d04, 1);
    target_0200136c(target_02206d10);
    target_01ff8540(P(0x24d8), target_02206d1c, 0, 0);
    target_01ff8540(P(0x25a0), target_02206d30, 0, 1);
    target_02009380(P(0x25f0), target_02206d48, 0, 0);
    target_02009380(P(0x2604), target_02206d5c, 0, 0);
    target_02009380(P(0x2618), target_02206d70, 0, 0);
    target_02009380(P(0x262c), target_02206d84, 0, 0);
    target_02009380(P(0x2640), target_02206d98, 0, 0);
    target_020085c0(0x25, 0);

    LOAD_ANIM(0x2678, 0x2750, target_02205da4, 0xa);
    LOAD_ANIM(0x35b0, 0x3688, target_02206424, 0x22);
    LOAD_ANIM(0x6768, 0x6840, target_02206024, 0x10);
    LOAD_ANIM(0x7f40, 0x8018, target_02205be4, 7);
    LOAD_ANIM(0x8a28, 0x8b00, target_0220128c, 3);
    LOAD_ANIM(0x8f50, 0x9028, target_0220154c, 6);
    LOAD_ANIM(0x98c8, 0x99a0, target_022010cc, 1);
    LOAD_ANIM(0x9b10, 0x9be8, target_0220118c, 2);
    LOAD_ANIM(0x9ec8, 0x9fa0, target_0220120c, 2);
    LOAD_ANIM(0xa280, 0xa358, target_0220134c, 4);
    LOAD_ANIM(0xa918, 0xa9f0, target_0220144c, 4);
    LOAD_ANIM(0xf030, 0xf108, target_0220110c, 1);

    target_0200f558(P(0x2750), 0x20);
    target_0200f5e0(P(0x28c0), 0x30);
    target_0200f5e0(P(0x2a30), 0x30);
    target_0200f610(P(0x2ba0), 0x20);
    target_0200f610(P(0x2d10), 0x20);
    target_0200f610(P(0x2e80), 0x20);
    target_0200f610(P(0x2ff0), 0x20);
    target_0200f5e0(P(0x3160), 0x30);
    target_0200f67c(P(0x32d0), 0x30);
    target_0200f67c(P(0x3440), 0x30);
    *(u8 **)P(0x67c0) = SUB38;
    target_0200ea20(P(0x6768), 0);

    for (i = 0; i < 4; i++) {
        u8 *group = P(0xc490) + i * 0xd8;
        s32 o = i * 0x170;
        u8 *a;
        u8 *b;
        u8 *c;
        u8 *base;
        u8 *row;

        target_02010eb0(P(0xc3b8), group);
        a = P(0xc7f0) + o;
        target_020118bc(a, RES0, RES1, 0);
        b = P(0xcdb0) + o;
        target_020118bc(b, RES0, RES1, 0);
        c = P(0xd370) + o;
        target_020118bc(c, RES0, RES1, 0);
        H(o + 0xc95c) = 0x28;
        H(o + 0xcf1c) = 0x28;
        H(o + 0xd4dc) = 0x28;
        target_0200aa2c(a + 0xc8, 0x3a);
        target_0200aa2c(c + 0xc8, (s16)(i + 0xa5));
        H(o + 0xc804) = 5;
        H(o + 0xd384) = 5;
        target_02010eb0(group, a);
        target_02010eb0(group, b);
        target_02010eb0(group, c);
        base = P(0xd930) + i * 0x5c0;
        row = s + i * 0x5c0;
        for (j = 0; j < 4; j++) {
            s32 q = j * 0x170;
            u8 *e = base + q;
            target_020118bc(e, RES0, RES1, 0);
            *(u16 *)(row + q + 0xda9c) = 0x28;
            target_0200aa2c(e + 0xc8, (s16)(j + 0x86));
            target_02010eb0(group, e);
        }
    }

    H(0x8c64) = (u16)((H(0x8c64) & ~0xc00) | 0x400);
    g = target_02205524;
    W(0x8e54) = GW(g, 0x2e8);
    W(0x8e58) = GW(g, 0x2ec) - 0x70;
    W(0x8e6c) = GW(g, 0x2e0);
    W(0x8e70) = GW(g, 0x2e4) - 0x70;
    W(0x8e74) = GW(g, 0x2d8);
    W(0x8e78) = GW(g, 0x2dc) - 0x70;

    for (i = 0; i < 4; i++) {
        s32 o = i * 0x170;
        u8 *a = P(0xb3e8) + o;
        u8 *e;

        target_020118bc(a, RES0, RES1, 0);
        target_0200aa2c(a + 0xc8, (s16)(i + 0xa5));
        H(o + 0xb554) = 0x28;
        target_02010eb0(P(0xafb0), P(0xb088) + i * 0xd8);
        target_02010eb0(P(0xb088) + i * 0xd8, a);
        target_020118bc(P(0xb9a8), RES0, RES1, 0);
        target_0200aa2c(P(0xba70), 0x55);
        H(0xbb14) = 0x28;
        target_02010eb0(P(0xafb0), P(0xb9a8));
        target_020118bc(P(0xbb18), RES0, RES1, 0);
        target_0200aa2c(P(0xbbe0), 0x3a);
        H(0xbc84) = 0x28;
        target_02010eb0(P(0xafb0), P(0xbb18));
        e = P(0xbc88) + o;
        target_020118bc(e, RES0, RES1, 0);
        target_0200aa2c(e + 0xc8, (s16)(i + 0x7a));
        H(o + 0xbdf4) = 0x28;
        H(o + 0xbc9c) = (u16)(i * 0xb + 0x29);
        H(o + 0xbc9e) = 0x1a;
        target_02010eb0(P(0xafb0), e);
    }

    *(u8 **)P(0xb008) = SUB38;
    g = target_02205524;
    W(0xb00c) = GW(g, 0x2d0);
    W(0xb010) = GW(g, 0x2d4) - 0x70;
    target_020118bc(P(0xc248), RES0, RES1, 0);
    H(0xc3b4) = 0x28;
    H(0xc25c) = 0x38;
    H(0xc25e) = 7;
    target_02010eb0(P(0xafb0), P(0xc248));

    for (i = 0; i < 2; i++) {
        u8 *e = P(0x9028) + (i + 1) * 0x170;
        target_0200d814(e + 0x24);
        target_0200d75c(e + 0x24, 0, -1, 0x48, 0, 4);
        target_0200d75c(e + 0x24, 8, -1, 0, 0, 0);
    }

    target_02011960(P(0x9758), 0, target_021a2c24);
    *(u8 **)P(0x9b68) = SUB38;
    *(u8 **)P(0x9f20) = SUB38;
    *(u8 **)P(0xa2d8) = SUB38;
    *(u8 **)P(0xf830) = SUB38;
    B(0xf7f9) = (u8)((B(0xf7f9) & ~1) | 1);
    target_02010eb0(P(0x38), P(0x7f40));
    target_02010eb0(P(0x38), P(0x35b0));
    target_02010eb0(P(0x38), P(0x2678));
    target_02010eb0(P(0x38), P(0xafb0));
    target_02010eb0(P(0x38), P(0x6768));
    target_02010eb0(P(0x38), P(0x8a28));
    target_02010eb0(P(0x38), P(0xc3b8));
    target_02010eb0(P(0x38), P(0xf030));
    target_02010eb0(P(0x38), P(0x8f50));
    target_02010eb0(P(0x38), P(0x98c8));
    target_02010eb0(P(0x38), P(0x9b10));
    target_02010eb0(P(0x38), P(0x9ec8));
    target_02010eb0(P(0x38), P(0xa280));
    target_02010eb0(P(0x38), P(0xa918));
    target_02010eb0(P(0x38), P(0xc84));
    target_02010eb0(P(0x38), P(0xfbd8));
    target_02010eb0(P(0x38), P(0x19c));
    target_02010eb0(P(0x38), P(0xf278));
    target_02010eb0(P(0x38), P(0xedc));
    target_02010eb0(P(0x38), P(0xf3e8));
    target_02010eb0(P(0x38), P(0xf7d8));
    target_02010eb0(P(0x38), P(0xf8b4));

    if (target_02046d6c(P(0xf8b4)) != 0) {
        target_02039d9c(s);
        target_02045e50(P(0xf3e8));
        *(u8 **)P(0xf440) = SUB38;
        target_020118bc(P(0xf278), RES0, RES1, 0);
        VCALL(P(0xf278), 0x38)(P(0xf278), target_0220114c, SUB38);
        target_0200ea20(P(0xf278), 0);
        B(0xf290) = 1;
        target_02046ca8(P(0xf8b4), RES0, RES1, 0, 0x29);
        *(u8 **)P(0xf90c) = SUB38;
        *(u8 **)P(0xf9cc) = P(0xf7d8);
        *(u8 **)P(0xf9d0) = P(0xedc);
        *(u8 **)P(0xf9d4) = P(0xf278);
        *(u8 **)P(0xf9d8) = P(0xf3e8);
        *(u8 **)P(0xf9c8) = P(0x19c);
        *(u8 **)P(0xf9c4) = P(0x2604);
        H(0xf98c) = 0x200;
        g = target_02205524;
        W(0xfb94) = GW(g, 0x2c8);
        W(0xfb98) = GW(g, 0x2cc) - 0x70;
    }
    *(u8 **)P(0xfc30) = SUB38;
    B(0x1b204) = 1;
    target_0203ac8c(P(0xfbd8), 0x370, 9, 0x68, 0x34);
    target_02038de4(s, 0);
    target_01ff82f0(P(0x25c8), 0x18, 0x10);
    r = target_02031490(target_021cb850);
    target_01ff8bc4(P(0x25c8), r);
    target_02016854(P(0x1b224), P(0x25c8), 0x27, 2);
    target_02037518(P(0x95e8));
    target_021fdc98(s);
    target_0200aa2c(P(0x9a68), target_021a2c68 == 0 ? 0x9e : 0x9f);
    target_021ff690(s);
    if (target_021a2c68 == 0) {
        target_0203b330(P(0xfbd8));
        r = target_02030f94(target_021cb850, target_021a2c64);
        target_0203b390(P(0xfbd8), r);
        target_021fbd7c(s);
        target_0200e47c(P(0xc84));
    } else if (target_021a2c68 == 1) {
        target_021f8a0c(s);
        target_021fe5a8(s);
        target_0200e360(P(0x28c0));
        target_0200e360(P(0x2a30));
        target_0200e360(P(0x2ba0));
        target_0200e360(P(0x2d10));
        target_0200e360(P(0x2e80));
        target_0200e360(P(0x2ff0));
        target_0200e360(P(0x3160));
        target_0200e360(P(0x32d0));
        target_0200e360(P(0x3440));
    }
    if (target_021a2c24 == 3) {
        VCALL(s, 0x40)(s);
        target_02038dd0(s);
        target_0200ee5c(P(0x99a0), 0, *(s32 *)target_020bfc00, *(s32 *)(target_020bfc00 + 4));
        target_0200e360(P(0x99a0));
    }
    target_02012198(P(0xf7d8), 1, 0x10, 1, 1);
    W(0xf88c) = *(s32 *)target_020bfc00;
    W(0xf890) = *(s32 *)(target_020bfc00 + 4);
    r = target_0200c3cc(target_021a2760, 0xe0022);
    g = target_021cb850;
    g[0x34] = 0;
    flag = target_020ab570(g + 0x1c, r) == 0;
    target_0200604c(target_020ca010, flag ? 0x1b : 0x19);
    if (target_02039dbc() != 0) {
        target_02005f30(target_020ca010, flag ? 0x10f : 0x164);
    }
}
