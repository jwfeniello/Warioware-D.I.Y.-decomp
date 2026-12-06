#include "src/guided_codegen/usa/member_callback.h"
typedef MemberCallbackRecord CB;
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 target_01ff8540(...);
s32 target_0200136c(...);
s32 target_02003b50(...);
s32 target_02003e9c(...);
s32 target_02005f30(...);
s32 target_0200604c(...);
s32 target_02007a58(...);
s32 target_02007eb0(...);
s32 target_020085c0(...);
s32 target_020088e0(...);
s32 target_02008ddc(...);
s32 target_02008e20(...);
s32 target_02009380(...);
s32 target_02009b20(...);
s32 target_0200aa2c(...);
s32 target_0200aff0(...);
s32 target_0200b288(...);
s32 target_0200b360(...);
s32 target_0200c2e0(...);
s32 target_0200c3cc(...);
s32 target_0200e47c(...);
s32 target_0200e4a4(...);
s32 target_0200ea20(...);
s32 target_0200ee2c(...);
s32 target_0200f388(u8 *, s32, s32, u8 *, CB);
s32 target_0200f3b4(u8 *, s32, s32, u8 *, CB);
s32 target_02010eb0(...);
s32 target_020114b0(...);
s32 target_020118bc(...);
s32 target_02011cc8(...);
s32 target_02011dbc(...);
s32 target_02011ddc(...);
s32 target_02012198(...);
s32 target_02016854(...);
s32 target_0202be60(...);
s32 target_02035678(...);
s32 target_020375f0(...);
s32 target_02038de4(...);
s32 target_02046ca8(...);
s32 target_02046d6c(...);
s32 target_021dfa90(...);
s32 target_021e0d18(...);
s32 target_021e1088(...);
s32 target_021e13f8(...);
s32 target_021e1954(...);
s32 target_021e19c0(...);

extern u32 target_020bfc00[];
extern s32 target_020c0b68;
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern s32 target_021a2c30;
extern u8 target_021a2d24[];
extern u32 target_021cb86c;
extern u8 target_021e1c0c[];
extern u8 target_021e1c8c[];
extern u8 target_021e1d0c[];
extern u8 target_021e1d8c[];
extern u8 target_021e2dcc[];
extern u8 target_021e3040[];
extern u32 target_021e3138[];
extern u8 target_021e3204[];
extern u8 target_021e3584[];
extern u8 target_021e3684[];
extern u8 target_021e3ac4[];
extern u8 target_021e3ad0[];
extern u8 target_021e3adc[];
extern u8 target_021e3ae8[];
extern u8 target_021e3af4[];
extern u8 target_021e3b00[];
extern u8 target_021e3b0c[];
extern u8 target_021e3b1c[];
extern u8 target_021e3b28[];
extern u8 target_021e3b34[];
extern u8 target_021e3b40[];
extern u8 target_021e3b54[];
extern u8 target_021e3b68[];
extern u8 target_021e3b7c[];
}

#define W(o) (*(u32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define S(o) (*(s16 *)(p + (o)))
#define B(o) (*(u8 *)(p + (o)))
struct SceneHead { u8 head[0x38]; };
struct SceneNode { u8 node[4]; };
struct SceneObject : SceneHead, SceneNode {};
#define BASE ((u8 *)static_cast<SceneNode *>((SceneObject *)(p)))

struct BF { u16 lo : 10; u16 v : 2; u16 hi : 4; };
struct Sub100 { u8 pad[0x64]; BF bf; };
struct Ent174 { u8 pad[0x100]; Sub100 sub; u8 pad2[0x174 - 0x100 - 0x66]; };
struct WBits { u8 a : 3; u8 b3 : 1; u8 c : 4; };
struct Big { u8 pad[0x13f10]; s16 x; s16 y; u8 pad2[8]; WBits bits; };
struct Wid170 { u8 pad[0x14]; s16 x; s16 y; u8 pad2[0x170 - 0x18]; };
struct WidB { u8 pad[0x14]; s16 x; s16 y; u8 pad2[8]; WBits bits; u8 pad3[0x170 - 0x21]; };
struct Scene15 { u8 pad[0x13efc]; WidB w[0x11]; };
typedef void (SceneObject::*Action)();
typedef void (SceneNode::*Callback)();
extern "C" void ov015_021dee74_usa_Function(u8 *p) {
    u8 *g;
    s32 r;
    u8 flag;

    target_021dfa90(p);
    target_02035678(p);
    { u32 *cb = (u32 *)((u8 *)&target_021cb86c + 0); W(0x21aa0) = *cb;
    target_0202be60(target_021a2d24, p + 0x24c8, 0, 7, *cb); }
    target_0200c2e0(target_021a2760, 0x34);
    target_0200c2e0(target_021a2760, 0x35);
    g = target_020c94f4;
    target_02003b50(g);
    *(u32 *)(g + 0x130) = 0;
    *(u32 *)(g + 0x188) = 7;
    *(u32 *)(g + 0x14c) = 1;
    *(u32 *)(g + 0x158) = 4;
    *(u32 *)(g + 0x190) = 1;
    *(u32 *)(g + 0x18c) = 2;
    *(u32 *)(g + 0x10) = 0x17;
    *(u32 *)(g + 0x138) = 0x1b;
    target_02003e9c(g);
    target_0200136c(target_021e3ac4);
    target_02007a58(target_021a0a6c + 0xc * target_02007eb0(0x14), target_021e3ad0, 0);
    target_02007a58(target_021a0a6c + 0xc * target_02007eb0(0x24), target_021e3ad0, 0);
    target_02007a58(target_021a0a6c + 0xc * target_02007eb0(0x18), target_021e3adc, 0);
    target_02007a58(target_021a0a6c + 0xc * target_02007eb0(0x28), target_021e3adc, 0);
    target_020088e0(0x14, target_021e3ae8, 0, 1);
    target_020088e0(0x24, target_021e3ae8, 0, 1);
    target_0200aff0(0x10, target_021e3af4, 0, 1);
    target_0200aff0(0x20, target_021e3af4, 0, 1);
    target_02009b20(target_021a0ad0);
    target_02008ddc(target_021a0b34, 3, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    target_02008e20(target_021a0ae4, 0);
    target_02008e20(target_021a0af8, 0);
    target_02008e20(target_021a0b0c, 0);
    target_02008e20(target_021a0b20, 0);
    target_02008e20(target_021a0b34, 0);
    target_02008e20(target_021a0b48, 0);
    target_02008e20(target_021a0b5c, 0);
    target_02009380(target_021a0ad0, target_021e3b00, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    {
    u32 *tbl = target_021e3138;
    u8 *base = p + 0x12570;
    for (s32 i = 0; i < 2; i++) {
        target_02009380(base + i * 0x14, tbl[i], 0, 0);
    }
    }
    target_02009380(p + 0x12598, target_021e3b0c, 0, 0);
    W(0x124c8) = target_0200b288(p + 0x124d0, target_021e3b1c, 0);
    W(0x124cc) = target_0200b360(p + 0x124d4, target_021e3b28, 0);
    target_0200136c(target_021e3b34);
    target_01ff8540(p + 0x124d8, target_021e3b40, 0, 0);
    target_02009380(p + 0x12534, target_021e3b54, 0, 0);
    target_02009380(p + 0x12548, target_021e3b68, 0, 0);
    target_02009380(p + 0x1255c, target_021e3b7c, 0, 0);
    target_020085c0(0x14, 0);
    target_020085c0(0x15, 0);
    target_020085c0(0x16, 0);
    target_020085c0(0x17, 0);
    target_020085c0(0x24, 0);
    target_020085c0(0x25, 0);
    target_020085c0(0x26, 0);
    target_020085c0(0x27, 0);
    target_020085c0(0x27, 1);

    target_02011ddc(p + 0x125b4, p + 0x1269c, target_021e1c0c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x12984, p + 0x12a5c, target_021e3584, 4, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x1301c, p + 0x130f4, target_021e2dcc, 4, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x136b4, p + 0x1378c, target_021e1c8c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x13a6c, p + 0x13b44, target_021e1d0c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x13e24, p + 0x13efc, target_021e3684, 0x11, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x1576c, p + 0x15844, target_021e1d8c, 2, BASE, W(0x124d0), W(0x124d4), 0);
    target_020114b0(p + 0x15b24, p + 0x15bfc, target_021e3204, 2, BASE, W(0x124d0), W(0x124d4), 0);
    target_02011dbc(p + 0x125b4, BASE, static_cast<Callback>(((Action *)target_021e3040)[5]));
    target_02010eb0(p + 0x38, p + 0x125b4);
    target_02010eb0(p + 0x38, p + 0x12984);
    target_02010eb0(p + 0x38, p + 0x1301c);
    target_02010eb0(p + 0x38, p + 0x13a6c);
    target_02010eb0(p + 0x38, p + 0x136b4);
    target_02010eb0(p + 0x38, p + 0x13e24);
    target_02010eb0(p + 0x38, p + 0x1576c);
    target_02010eb0(p + 0x38, p + 0x15b24);
    target_02010eb0(p + 0x38, p + 0x15edc);
    target_02010eb0(p + 0x38, p + 0x16454);
    target_02010eb0(p + 0x38, p + 0xc84);
    target_02010eb0(p + 0x38, p + 0x19c);
    target_02010eb0(p + 0x38, p + 0x1606c);
    target_02010eb0(p + 0x38, p + 0x16148);
    target_02046ca8(p + 0x16148, W(0x124d0), W(0x124d4), 0, 0x22);
    W(0x161a0) = (u32)BASE;
    W(0x16260) = (u32)(p + 0x1606c);
    W(0x16264) = (u32)(p + 0xedc);
    W(0x1625c) = (u32)(p + 0x19c);
    W(0x16258) = (u32)(p + 0x12548);
    H(0x16220) = 0x200;
    *(Callback *)(p + 0x16428) = static_cast<Callback>(((Action *)target_021e3040)[27]);
    *(Callback *)(p + 0x16430) = static_cast<Callback>(((Action *)target_021e3040)[9]);
    target_02046d6c(p + 0x16148);
    target_02038de4(p, target_0200c3cc(target_021a2760, 0x350000));
    B(0x2334) = 1;
    W(0x164ac) = (u32)BASE;
    target_0200ea20(p + 0x16454, 0);
    target_02011cc8(p + 0x125b4, (s16)target_021a2c30);
    for (s32 i = 0; i < 2; i++) {
        flag = (i != target_021a2c30) ? 1 : 0;
        ((Ent174 *)(p + 0x1269c))[i].sub.bf.v = flag;
    }
    target_020118bc(p + 0x15edc, W(0x124d0), W(0x124d4), 0);
    H(0x15ef0) = 0x80;
    H(0x15ef2) = 0x6c;
    W(0x15f34) = (u32)BASE;
    target_0200ea20(p + 0x15edc, 0);
    target_0200f388(p + 0x13a6c, 0x48, 8, BASE, *(CB *)target_020bfc00);
    target_0200e4a4(p + 0x13a6c);
    target_0200ee2c(p + 0x13a6c, 1);
    target_0200f3b4(p + 0x133d4, 0x48, 8, BASE, *(CB *)target_020bfc00);
    W(0x160c4) = (u32)BASE;
    B(0x1608d) = (B(0x1608d) & ~1) | 1;
    target_02012198(p + 0x1606c, 1, 0x10, 1, 1);
    *(CB *)(p + 0x16120) = *(CB *)target_020bfc00;
    target_02016854(p + 0x12528, p + 0x12500, 0x27, 2);
    W(0x12528) = (u32)(p + 0x12500);
    target_021e0d18(p);
    target_0200ea20(p + 0x13e24, 1);
    target_0200ea20(p + 0x1576c, 0);
    target_0200ea20(p + 0x15b24, 1);
    target_021e13f8(p);
    if (target_020c0b68 == -1) {
        for (s32 i = 0; i < 5; i++) {
            if (((Scene15 *)p)->w[i + 1].bits.b3) {
                r = target_021e19c0(p, i);
                target_0200aa2c(p + 0x156c4, (s16)(r + 0x45));
                {
                    s16 y = ((Scene15 *)p)->w[i + 1].y;
                    s16 x = ((Scene15 *)p)->w[i + 1].x;
                    H(0x15610) = x;
                    H(0x15612) = y;
                }
                target_020c0b68 = i;
                target_021e1088(p);
                break;
            }
        }
    } else {
        r = target_021e19c0(p, target_020c0b68);
        target_0200aa2c(p + 0x156c4, (s16)(r + 0x45));
        {
            Wid170 *w = &((Wid170 *)(p + 0x13efc))[target_020c0b68 + 1];
            s16 y = w->y;
            s16 x = w->x;
            H(0x15610) = x;
            H(0x15612) = y;
        }
        target_021e1088(p);
    }
    r = target_0200c3cc(target_021a2760, target_020c0b68 + (W(0x21aa0) * 5 + 6 + 0x340000));
    target_020375f0(p + 0x13cb4, r);
    target_021e1954(p);
    target_0200e47c(p + 0x13a6c);
    target_0200604c(target_020ca010, 0x10);
    target_02005f30(target_020ca010, 0x155);
}




