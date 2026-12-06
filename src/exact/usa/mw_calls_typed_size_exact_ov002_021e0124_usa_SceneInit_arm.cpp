/* WarioWare D.I.Y., ARM946E-S. ov002 scene object initialisation. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn0)(u8 *);
typedef void (*VFn2)(u8 *, void *, u8 *);

extern "C" {
void target_021e1964(u8 *);
void target_02035678(u8 *);
void target_0200c2e0(void *, s32);
void target_02003b50(void *);
void target_02003e9c(void *);
void target_0200136c(void *);
void target_02007f08(void *, s32, void *, s32);
void target_02007994(u8 *, s32);
void target_02007a58(u8 *, void *, s32);
void target_020088e0(s32, void *, s32, s32);
void target_0200aff0(s32, void *, s32, s32);
void target_01ff8540(u8 *, void *, s32, s32);
void target_01ff82f0(u8 *, s32, s32);
void target_02009b20(void *);
void target_02008d08(void *, s32);
void target_02008ddc(void *, s32, s32);
void target_02009b8c(void *);
void target_02009380(u8 *, void *, s32, s32);
void target_021e74ac(u8 *, u32);
u32 target_0200b288(u8 *, void *, s32);
u32 target_0200b360(u8 *, void *, s32);
void target_020085c0(s32, s32);
void target_020114b0(u8 *, u8 *, void *, s32, u8 *, u32, u32, s32);
void target_0200efac(u8 *, s32, s32, s32, s32);
void target_0200e360(u8 *);
void target_0200f67c(u8 *, s32);
void target_02040a8c(u8 *, s32, s32, s32);
void target_02042af0(u8 *, u8 *);
void target_02042b08(u8 *, u8 *);
void target_02042b20(u8 *, u8 *);
void target_02042b3c(u8 *, u8 *);
void target_02042b54(u8 *, u8 *);
void target_02042bc4(u8 *, u8 *, u8 *, u8 *);
void target_02042b6c(u8 *, s32, u8 *);
void target_02042b98(u8 *, s32, u8 *);
void target_02042bf4(u8 *, s32, u8 *);
void target_02042c20(u8 *, u8 *);
void target_0200ea20(u8 *, s32);
void target_02039948(u8 *);
void target_0200f5a4(u8 *, s32);
void target_020118bc(u8 *, u32, u32, s32);
void target_0200aa2c(u8 *, s32);
void target_021e194c(u8 *, s32, s32);
int target_02010eb0(u8 *, u8 *);
void target_0203d88c(u8 *, u32, u32, s32);
void target_0200f4f8(u8 *, s32);
void target_0200f5e0(u8 *, s32);
void target_0200f610(u8 *, s32);
void target_021e751c(u8 *);
void target_02043688(u8 *);
void target_02043aa0(u8 *, s32);
void target_02008e20(void *, s32);
void target_02016fe4(u8 *, s32, s32, void *, s32, s32);
void target_020176ac(u8 *, s32);
void target_02045e50(u8 *);
s32 target_02046d6c(u8 *);
void target_02039d9c(u8 *);
void target_02046ca8(u8 *, u32, u32, s32, s32);
void target_021eb2c8(u8 *, s32, s32, s32);
void target_0200604c(void *, s32);
void target_02005f30(void *, s32);

extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021f2414[];
extern u8 target_021a0a6c[];
extern u8 target_021f2420[];
extern u8 target_021f2430[];
extern u8 target_021f2440[];
extern u8 target_021f2450[];
extern u8 target_021f2460[];
extern u8 target_021f2474[];
extern u8 target_021f2484[];
extern u8 target_021f2498[];
extern void *target_021ed31c[];
extern void *target_021ed33c[];
extern u8 target_021f24a8[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a0b5c[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern void *target_021ed3f0[];
extern s32 target_021a2c60;
extern u8 target_021f24bc[];
extern u32 target_021a2be0;
extern u8 target_021f24cc[];
extern u8 target_021f24dc[];
extern u8 target_021f24ec[];
extern u8 target_021f24fc[];
extern u8 target_021f250c[];
extern u8 target_021f2520[];
extern u8 target_021f2534[];
extern u8 target_021f2540[];
extern u8 target_021f2554[];
extern u8 target_021edcdc[];
extern u8 target_021ee09c[];
extern u8 target_021ee49c[];
extern u8 target_021ed75c[];
extern u8 target_021ed69c[];
extern u8 target_021ed59c[];
extern u8 target_021ed61c[];
extern u8 target_021ef7c0[];
extern u8 target_021f088c[];
extern u8 target_021f0dcc[];
extern u8 target_021f0354[];
extern u8 target_021ed444[];
extern u8 target_021f170c[];
extern u8 target_021f11cc[];
extern u8 target_021f1d4c[];
extern u8 target_021a4d24[];
extern u8 target_021f070c[];
extern u8 target_021a2b68;
extern u8 target_021f014c[];
extern u8 target_021f01cc[];
extern u8 target_021ed51c[];
extern u8 target_021f060c[];
extern u8 target_021a0b48[];
extern u8 target_021a0a38[];
extern u8 target_021ed484[];
extern s32 target_020c0b64;
extern u8 target_0219f010[];
extern u8 target_020ca010[];
}

#define B8(o) (*(u8 *)(p + (o)))
#define H16(o) (*(u16 *)(p + (o)))
#define S16(o) (*(s16 *)(p + (o)))
#define W32(o) (*(u32 *)(p + (o)))
#define G8(g, o) (*(u8 *)((g) + (o)))
#define G32(g, o) (*(u32 *)((g) + (o)))
struct Rec40 { s16 a, x, y; u8 pad[0x3a]; };
struct Ent { u8 b[0x18]; u8 flag; u8 rest[0x157]; };
struct SceneL { u8 pad[0xd5a4]; Ent ents[0x16]; };
struct Head { u8 pad[0x38]; };
struct Owner { int dummy; };
struct Scene : Head, Owner {};
struct Attr2 { u16 low : 10, mid : 2, high : 4; };
struct Bits3 { u8 lo : 3, b3 : 1; };
struct VS { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); };
struct Bits8 { u8 all; };
struct BF8 { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; };
struct Bit0 { u8 b : 1; };
#define OWN ((u8 *)static_cast<Owner *>((Scene *)p))
#define INIT(a, b, tbl, n, res) \
    target_020114b0(p + (a), p + (b), (tbl), (n), OWN, W32(res), W32((res) + 4), 0)
#pragma always_inline on
struct Vec2 { s32 x, y; };
#define POS(dst, src)     { Vec2 t_ = *(Vec2 *)(target_021ef7c0 + (src)); t_.y -= 0x70; *(Vec2 *)(p + (dst)) = t_; }
#define ADDOBJ(o) target_02010eb0(p + 0x38, p + (o))

extern "C" void ov002_021e0124_usa_SceneInit(u8 *p)
{

    u32 saved;
    u8 v;
    u8 flag;

    target_021e1964(p);
    target_02035678(p);
    target_0200c2e0(target_021a2760, 5);
    target_0200c2e0(target_021a2760, 6);
    target_02003b50(target_020c94f4);
    G32(target_020c94f4, 0x138) = 0x15;
    G32(target_020c94f4, 0x194) = 0;
    G32(target_020c94f4, 0x190) = 1;
    G32(target_020c94f4, 0x198) = 2;
    G32(target_020c94f4, 0x18c) = 3;
    G32(target_020c94f4, 0x13c) = 0;
    G32(target_020c94f4, 0x14c) = 1;
    G32(target_020c94f4, 0x15c) = 0;
    G32(target_020c94f4, 0x174) = 0;
    G32(target_020c94f4, 0x148) = 1;
    G32(target_020c94f4, 0x158) = 5;
    G32(target_020c94f4, 0x170) = 3;
    G32(target_020c94f4, 0x188) = 7;
    G32(target_020c94f4, 0x224) = 0x1f;
    G32(target_020c94f4, 0x234) = 0x1d;
    G32(target_020c94f4, 0x4) = 2;
    G32(target_020c94f4, 0x10) = 0x13;
    G32(target_020c94f4, 0x68) = 0;
    G32(target_020c94f4, 0x70) = 1;
    G32(target_020c94f4, 0x6c) = 2;
    G32(target_020c94f4, 0x64) = 3;
    G32(target_020c94f4, 0x14) = 0;
    G32(target_020c94f4, 0x24) = 0;
    G32(target_020c94f4, 0x34) = 2;
    G32(target_020c94f4, 0x38) = 1;
    G32(target_020c94f4, 0x50) = 1;
    G32(target_020c94f4, 0x20) = 1;
    G32(target_020c94f4, 0x30) = 1;
    G32(target_020c94f4, 0x48) = 5;
    G32(target_020c94f4, 0x60) = 3;
    G32(target_020c94f4, 0x114) = 0;
    G32(target_020c94f4, 0xd4) = 0;
    G32(target_020c94f4, 0xdc) = 0;
    G32(target_020c94f4, 0xd8) = 0;
    G32(target_020c94f4, 0xe0) = 0xc0;
    target_02003e9c(target_020c94f4);

    target_0200136c(target_021f2414);
    target_02007f08(target_021a0a6c, 0x34, target_021f2420, 0);
    target_02007f08(target_021a0a6c, 0x18, target_021f2430, 0);
    target_02007f08(target_021a0a6c, 0x28, target_021f2440, 0);
    target_02007994(p + 0x2750, 0x100);
    target_02007a58(p + 0x2750, target_021f2450, 0);
    target_020088e0(0x34, target_021f2460, 0, 1);
    target_0200aff0(0x10, target_021f2474, 0, 1);
    target_0200aff0(0x10, target_021f2484, 0x18000, 1);
    target_0200aff0(0x20, target_021f2498, 0, 1);
    for (s32 i = 0; i < 4; i++) {
        target_01ff8540(p + 0x24f8 + i * 0x28, target_021ed31c[i], 0, 1);
        target_01ff8540(p + 0x2598 + i * 0x28, target_021ed33c[i], 0, 1);
    }
    target_01ff8540(p + 0x2638, target_021f2460, 0, 1);
    target_01ff8540(p + 0x2660, target_021f24a8, 0, 1);
    target_01ff82f0(p + 0x2688, 0x17, 0x11);

    target_02009b20(target_021a0ad0);
    target_02008d08(target_021a0b34, 3);
    target_02008d08(target_021a0b5c, 3);
    target_02008d08(target_021a0af8, 2);
    target_02008ddc(target_021a0b0c, 3, 0);
    target_02009b8c(target_021a0ad0);
    G8(target_021a0ad0, 0x10) = 1;
    G8(target_021a0ad0, 0x24) = 1;
    G8(target_021a0ad0, 0x38) = 1;
    G8(target_021a0ad0, 0x4c) = 1;
    G8(target_021a0ad0, 0x60) = 1;
    G8(target_021a0ad0, 0x74) = 1;
    G8(target_021a0ad0, 0x9c) = 1;
    G8(target_021a0ad0, 0x88) = 1;
    for (s32 i = 0; i < 4; i++) {
        target_02009380(p + 0x26b0 + i * 0x14,
                        target_021ed3f0[i + (target_021a2c60 == 2 ? 4 : 0)], 0, 0);
    }
    target_02009380(p + 0x2700, target_021f24bc, 0, 0);
    target_021e74ac(p, target_021a2be0);

    W32(0x24c8) = target_0200b288(p + 0x24d0, target_021f24cc, 0);
    W32(0x24cc) = target_0200b360(p + 0x24d4, target_021f24dc, 0);
    W32(0x24d8) = target_0200b288(p + 0x24e0, target_021f24ec, 0);
    W32(0x24dc) = target_0200b360(p + 0x24e4, target_021f24fc, 0);
    W32(0x24e8) = target_0200b288(p + 0x24f0, target_021f250c, 0);
    W32(0x24ec) = target_0200b360(p + 0x24f4, target_021f2520, 0);
    target_020085c0(0x27, 0);
    target_0200136c(target_021f2534);
    target_02009380(p + 0x2728, target_021f2540, 0, 0);
    target_02009380(p + 0x273c, target_021f2554, 0, 0);

    INIT(0x275c, 0x2834, target_021edcdc, 0xf, 0x24e0);
    W32(0x27b4) = (u32)OWN;
    target_0200efac(p + 0x275c, 0, -0xc0, 0x10, 2);
    target_0200e360(p + 0x275c);
    for (s32 i = 0; i <= 4; i++) {
        u8 *e = p + 0x2834 + i * 0x170;
        ((Attr2 *)(e + 0x164))->mid = 1;
    }

    INIT(0x1107c, 0x11154, target_021ee09c, 0x10, 0x24e0);
    W32(0x110d4) = (u32)OWN;
    target_0200f67c(p + 0x1107c, 0x40);

    target_02040a8c(p + 0x12854, 0x25, 0, 0);
    W32(0x12b04) = (u32)OWN;
    INIT(0x12854, 0x12b10, target_021ee49c, 0x26, 0x24e0);
    target_02042af0(p + 0x12854, p + 0x12b10);
    target_02042b08(p + 0x12854, p + 0x12c80);
    target_02042b20(p + 0x12854, p + 0x12df0);
    target_02042b3c(p + 0x12854, p + 0x130d0);
    target_02042b54(p + 0x12854, p + 0x12f60);
    target_02042bc4(p + 0x12854, p + 0x13240, p + 0x133b0, p + 0x13520);
    for (s32 i = 0; i < 0xf; i++)
        target_02042b6c(p + 0x12854, i, p + 0x12b10 + (i + 8) * 0x170);
    for (s32 i = 0; i < 6; i++)
        target_02042b98(p + 0x12854, i, p + 0x12b10 + (i + 0x17) * 0x170);
    for (s32 i = 0; i < 6; i++)
        target_02042bf4(p + 0x12854, i, p + 0x12b10 + (i + 0x1d) * 0x170);
    target_02042c20(p + 0x12854, p + 0x15d60);
    H16(0x1288c) = 0x100;

    INIT(0x161b0, 0x16288, target_021ed75c, 0xa, 0x24e0);
    W32(0x16208) = (u32)OWN;
    target_0200f67c(p + 0x161b0, 0x40);

    target_02040a8c(p + 0x170e8, 0x25, 2, 0);
    target_02042af0(p + 0x170e8, p + 0x173d8);
    target_02042b08(p + 0x170e8, p + 0x17548);
    W32(0x17398) = (u32)OWN;
    INIT(0x170e8, 0x173d8, target_021ed69c, 3, 0x24e0);
    H16(0x170fc) = 0x44;
    H16(0x170fe) = 0x20;
    H16(0x17120) = 0x100;

    INIT(0x17828, 0x17900, target_021ed59c, 2, 0x24e0);
    W32(0x17880) = (u32)OWN;
    target_0200ea20(p + 0x17a70, 0);
    target_02039948(p + 0x17900);

    INIT(0x17be0, 0x17cb8, target_021ed61c, 2, 0x24e0);
    W32(0x17c38) = (u32)OWN;
    target_0200ea20(p + 0x17cb8, 0);

    W32(0x3e1c) = (u32)OWN;
    H16(0x3dd8) = 0x80;
    H16(0x3dda) = 0x60;
    H16(0x3dde) = 0x80;
    H16(0x3de0) = 0x60;
    POS(0x3e30, 0x1c8);

    INIT(0x3e8c, 0x3f64, target_021f088c, 9, 0x24d0);
    for (s32 i = 0; i < 4; i++)
        (*(u8 *)(p + i * 0x170 + 0x4750)) = (u8)i;
    W32(0x3ee4) = (u32)OWN;

    INIT(0x4c54, 0x4d2c, target_021f0dcc, 0x10, 0x24d0);
    for (s32 i = 0; i < 3; i++)
        (*(u8 *)(p + i * 0x170 + 0x53a8)) = (u8)i;
    W32(0x4cac) = (u32)OWN;
    target_0200f5a4(p + 0x62bc, 0x20);

    INIT(0x642c, 0x6504, target_021f0354, 3, 0x24d0);
    B8(0x68a0) = 0;
    W32(0x6484) = (u32)OWN;

    INIT(0x6954, 0x6a2c, target_021ed444, 1, 0x24d0);
    W32(0x69ac) = (u32)OWN;

    INIT(0x6b9c, 0x6c74, target_021f170c, 0x19, 0x24d0);
    W32(0x6bf4) = (u32)OWN;
    for (s32 i = 0; i < 3; i++)
        (*(u8 *)(p + i * 0x170 + 0x7180)) = (u8)i;

    INIT(0x9064, 0x913c, target_021f11cc, 0x15, 0x24d0);
    W32(0x90bc) = (u32)OWN;

    INIT(0xaf6c, 0xb044, (void *)target_021f1d4c, 0x1a, 0x24d0);
    for (s32 i = 0; i < 0x16; i++) {
        s32 off = i * 0x170;
        target_020118bc((u8 *)((SceneL *)p)->ents + off, W32(0x24d0), W32(0x24d4), 0);
        target_0200aa2c((u8 *)((SceneL *)p)->ents + off + 0xc8, 0x70);
        target_0200ea20((u8 *)((SceneL *)p)->ents + off, 0);
        *(p + off + 0xd5bc) = 1;
        target_021e194c((u8 *)((SceneL *)p)->ents + off, ((Rec40 *)target_021f1d4c)[i].x, ((Rec40 *)target_021f1d4c)[i].y);
        target_02010eb0(p + 0xaf6c, (u8 *)((SceneL *)p)->ents + off);
    }
    W32(0xafc4) = (u32)OWN;

    if (G8(target_021a4d24, 0xa94) != 0 && (G32(target_021a4d24, 0xb2c) & 0x20000) != 0)
        flag = 1;
    else
        flag = 0;
    ((Bits3 *)(p + 0x2dc53))->b3 = flag;
    if (((Bits3 *)(p + 0x2dc53))->b3 == 0) {
        for (s32 i = 0; i <= 8; i++) {
            (*(s16 *)(p + i * 0x170 + 0xb058)) += 0x10;
            (*(s16 *)(p + i * 0x170 + 0xd5b8)) += 0x10;
        }
        S16(0xd2d8) += 0x10;
        for (s32 i = 9; i <= 0x11; i++) {
            (*(s16 *)(p + i * 0x170 + 0xb058)) -= 0x10;
            (*(s16 *)(p + i * 0x170 + 0xd5b8)) -= 0x10;
        }
        S16(0xd168) -= 0x10;
        for (s32 i = 0x12; i <= 0x15; i++) {
            target_0200ea20(p + 0xb044 + i * 0x170, 0);
            (*(s16 *)(p + i * 0x170 + 0xb05a)) -= 0xc0;
            target_0200ea20(p + 0xd5a4 + i * 0x170, 0);
            (*(s16 *)(p + i * 0x170 + 0xd5ba)) -= 0xc0;
        }
        target_0200ea20(p + 0xd434, 0);
        S16(0xd44a) -= 0xc0;
    }

    INIT(0xf544, 0xf61c, target_021f070c, 6, 0x24d0);
    W32(0xf59c) = (u32)OWN;
    target_0203d88c(p + 0x18128, W32(0x24f0), W32(0x24f4), 0x300);
    W32(0x18180) = (u32)OWN;
    POS(0x21ae8, 0x3f0);
    POS(0x21af0, 0x170);
    POS(0x21af8, 0x458);
    POS(0x21b00, 0x1c0);
    B8(0x21adc) = target_021a2b68;

    INIT(0xfebc, 0xff94, target_021f014c, 2, 0x24d0);
    W32(0xff14) = (u32)OWN;
    target_0200f4f8(p + 0x10104, 0x20);

    INIT(0x10274, 0x1034c, target_021f01cc, 2, 0x24d0);
    W32(0x102cc) = (u32)OWN;
    target_0200f67c(p + 0x1034c, 0x30);
    target_0200f5e0(p + 0x104bc, 0x30);

    INIT(0x1062c, 0x10704, target_021ed51c, 2, 0x24d0);
    W32(0x10684) = (u32)OWN;
    target_0200f67c(p + 0x10704, 0x3a);
    target_0200f5e0(p + 0x10874, 0x3a);

    INIT(0x109e4, 0x10abc, target_021f060c, 4, 0x24d0);
    W32(0x10a3c) = (u32)OWN;
    target_0200f610(p + 0x10c2c, 0x20);
    target_0200f610(p + 0x10d9c, 0x20);
    target_0200f610(p + 0x10f0c, 0x20);

    if (target_021a2c60 != 1 && target_021a2c60 == 2) {
        target_0200ea20(p + 0x4244, 0);
        target_0200ea20(p + 0x43b4, 0);
        target_0200ea20(p + 0x4974, 0);
        target_0200ea20(p + 0x4ae4, 0);
    }

    target_020118bc(p + 0x21b0c, W32(0x24d0), W32(0x24d4), 0);
    H16(0x21b20) = 0x80;
    H16(0x21b22) = 0x74;
    W32(0x21b64) = (u32)OWN;
    POS(0x21bc0, 0x1d0);
    target_0200ea20(p + 0x21b0c, 0);
    W32(0x17ff0) = (u32)OWN;
    W32(0x180b8) = (u32)OWN;

    ADDOBJ(0x3e8c);
    ADDOBJ(0x4c54);
    ADDOBJ(0x642c);
    ADDOBJ(0x6954);
    ADDOBJ(0x6b9c);
    ADDOBJ(0x9064);
    ADDOBJ(0xaf6c);
    ADDOBJ(0xfebc);
    ADDOBJ(0x275c);
    ADDOBJ(0x3dc4);
    ADDOBJ(0x1107c);
    ADDOBJ(0x161b0);
    ADDOBJ(0x12854);
    ADDOBJ(0x170e8);
    ADDOBJ(0x18128);
    ADDOBJ(0x10274);
    ADDOBJ(0x1062c);
    ADDOBJ(0x109e4);
    ADDOBJ(0x17828);
    ADDOBJ(0x17be0);
    ADDOBJ(0x17f98);
    ADDOBJ(0x18060);
    ADDOBJ(0x225e4);
    ADDOBJ(0x21b0c);
    ADDOBJ(0x19c);
    ADDOBJ(0xf544);
    ADDOBJ(0x22168);
    ADDOBJ(0xedc);
    ADDOBJ(0x21c9c);
    ADDOBJ(0x2208c);
    ADDOBJ(0x222d8);

    target_021e751c(p);
    W32(0x220e4) = (u32)OWN;
    ((Bit0 *)(p + 0x220ad))->b = 1;
    target_02043688(p + 0x23e8);
    target_02043aa0(p + 0x23e8, 0x18);
    target_02008e20(target_021a0b48, 0);

    saved = G32(target_020c94f4, 0x60);
    G32(target_020c94f4, 0x60) = 4;
    target_02003e9c(target_020c94f4);
    target_02016fe4(p + 0x22e4, 0x17, 1, target_021a0a38, 2, 0x15);
    G8(target_021a0ad0, 0x4c) = 1;
    B8(0x2334) = 1;
    target_020176ac(p + 0x22e4, 0);
    G32(target_020c94f4, 0x60) = saved;
    target_02003e9c(target_020c94f4);

    ((BF8 *)(p + 0x2dc52))->b5 = 1;
    ((BF8 *)(p + 0x2dc52))->b6 = 0;
    ((BF8 *)(p + 0x2dc52))->b7 = 0;
    W32(0x2dc70) = 0;
    W32(0x2dc74) = 0;
    B8(0x2dc52) = (u8)(B8(0x2dc52) | 4);
    target_02045e50(p + 0x21c9c);
    W32(0x21cf4) = (u32)OWN;

    if (target_02046d6c(p + 0x222d8) != 0) {
        u8 *obj;
        target_02039d9c(p);
        target_020118bc(p + 0x22168, W32(0x24d0), W32(0x24d4), 0);
        obj = p + 0x22168;
        (*(VFn2 *)(*(u8 **)obj + 0x38))(obj, target_021ed484, OWN);
        target_0200ea20(p + 0x22168, 0);
        B8(0x22180) = 1;
        target_02046ca8(p + 0x222d8, W32(0x24d0), W32(0x24d4), 0, 0x71);
        W32(0x22330) = (u32)OWN;
        W32(0x223f0) = (u32)(p + 0x2208c);
        W32(0x223f4) = (u32)(p + 0xedc);
        W32(0x223f8) = (u32)(p + 0x22168);
        W32(0x223fc) = (u32)(p + 0x21c9c);
        W32(0x223ec) = (u32)(p + 0x19c);
        W32(0x223e8) = (u32)(p + 0x2728);
        H16(0x223b0) = 0x300;
        POS(0x225c0, 0x1e0);
        POS(0x225c8, 0x40);
        ((VS *)p)->v16();
    }

    target_021eb2c8(p, 0x1000, 0x1000, 1);
    if (target_021a2c60 != 1) {
        if (target_021a2b68 != 0 && target_020c0b64 == 4) {
            G8(target_0219f010, 0xd3) = 1;
            G32(target_0219f010, 0xd4) = 0;
        }
        target_0200604c(target_020ca010, 0xc);
        target_02005f30(target_020ca010, 0x151);
    } else {
        target_0200604c(target_020ca010, 0x14);
        target_02005f30(target_020ca010, 0x170);
    }
}
