typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFunc)(void *, s32);

extern "C" {
void target_02001c50(u8 *, s32);
u8 *target_020059b4(u8 *);
void target_021e19d8(u8 *, s32, s32);
void target_02005ba4(u8 *, s32);
void target_02005bb0(u8 *, s32);
void target_0208c3d0(u8 *, s32, s32);
void target_0208c3b0(u8 *, s32, s32);
void target_021e24f4(u8 *);
void target_021e2804(u8 *);
void target_021e2b54(u8 *);
void target_021e26e8(u8 *);
void target_0200ea20(u8 *, s32);
void target_0200aa6c(u8 *, s32);
void target_0200aa2c(u8 *, s32);
void target_021e14fc(u8 *, s32);
void target_021e2aa8(u8 *);
void target_021e06b8(u8 *, s32);
void target_021e14b8(u8 *);
void target_021e0b74(u8 *, s32);
void target_02009380(u8 *, u8 *, s32, s32);
s32 target_0200c558(s32, s32, s32, s32, s32);
s32 target_0200c4b8(s32, s32, s32, s32, s32);
s32 target_02007eb0(s32);
void target_02007a6c(u8 *, u8 *, s32, s32, s32);
void target_02005f8c(u8 *, s32);
void target_02012198(u8 *, s32, s32, s32, s32);
void target_021e22f8(u8 *);
void target_021e18fc(u8 *);

extern u8 target_020c97d8[];
extern u8 target_021e47a0[];
extern u8 target_021a0ae4[];
extern u8 target_021e6344[];
extern u8 target_021e635c[];
extern u8 target_021e637c[];
extern u8 target_021a0a6c[];
extern u8 target_021a4d24[];
extern u8 target_021cad24[];
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021e5b20[];
}

#define W(o) (*(s32 *)(t + (o)))
#define H(o) (*(u16 *)(t + (o)))
#define VB (*(s32 *)(t + (*(s32 **)t)[-3] + 0x1c))
struct Pos { s32 x, y; };
struct Pos2 { s32 v[2]; };
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
#define VCALL(o) ((VObj *)(t + (o)))->v3(VB)
#define COMMIT() target_02001c50(t + 0x1494c, VB)
#define TIME W(0x14958)
#define SPEED W(0x150a8)
#define TABLE(i) (*(s32 *)(target_021e47a0 + (i) * 0x4c))

#define Decay(t, step, min) do { s32 s_ = SPEED - (step); SPEED = s_; if (s_ < (min)) SPEED = (min); } while (0)

extern "C" void ov011_021deca4_usa_Function(u8 *t)
{
    if (t[0x14948] != 0) {
        VCALL(0x1418c);
        VCALL(0x255c);
        VCALL(0x146b4);
    } else {

    COMMIT();
    W(0x14968) = 0;
    s32 down = *(u16 *)(target_020059b4(target_020c97d8) + 4) != 0;
    if (down) {
        u16 x = *(u16 *)(target_020059b4(target_020c97d8) + 0);
        u16 y = *(u16 *)(target_020059b4(target_020c97d8) + 2);
        target_021e19d8(t, (s16)x, (s16)y);
        if (W(0x14bf8) != -1) {
            s32 sx = (s32)(x + W(0x14bf8)) / 2;
            s32 sy = (s32)(y + W(0x14bfc)) / 2;
            target_021e19d8(t, (s16)sx, (s16)sy);
        } else {
            target_02005ba4(t + 0x150c8, 0x13d);
        }
        s32 px = (s32)x - 0x80;
        if (px < -0x80)
            px = -0x80;
        if (px > 0x7f)
            px = 0x7f;
        target_0208c3d0(t + 0x150c8, 0xffff, px);
        s32 py = -(s32)(y - 0x60) * 8;
        if (py < -0x8000)
            py = -0x8000;
        if (py > 0x7fff)
            py = 0x7fff;
        target_0208c3b0(t + 0x150c8, 0xffff, py);
        W(0x14bf8) = x;
        W(0x14bfc) = y;
    } else {
        if (W(0x14bf8) != -1)
            target_02005bb0(t + 0x150c8, 0x10);
        W(0x14bf8) = -1;
        W(0x14bfc) = -1;
    }

    target_021e24f4(t);
    target_021e2804(t);
    target_021e2b54(t);

    switch (W(0x1494c)) {
    case 0:
        if (TIME >= 0x1e0000) {
            target_021e26e8(t);
            W(0x14950) = 1;
            COMMIT();
        }
        break;
    case 1:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x14000) {
            target_0200ea20(t + 0x12564, 1);
            target_0200aa6c(t + 0x1262c, 0x12);
            target_0200ea20(t + 0x126d4, 1);
            target_0200aa2c(t + 0x1279c, 0x14);
            target_0200ea20(t + 0x12844, 1);
            target_0200aa2c(t + 0x1290c, 0x14);
            W(0x14950) = 2;
            COMMIT();
        }
        break;
    case 2:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x46000) {
            target_021e14fc(t, TABLE(W(0x14964)) + 0x3a0003);
            target_0200aa2c(t + 0x1262c, 0x13);
            target_0200ea20(t + 0x126d4, 0);
            target_0200ea20(t + 0x12844, 0);
            W(0x14950) = 3;
            COMMIT();
        }
        break;
    case 3:
        Decay(t, 0x200, 0x1000);
        if (TIME >= 0x1e000) {
            target_021e2aa8(t);
            target_021e06b8(t, W(0x14964));
            W(0x14950) = 4;
            COMMIT();
        }
        break;
    case 4: {
        if (TIME > 0xd2000)
            target_021e14b8(t);
        s32 all = 1;
        s32 i;
        if (W(0x14b64) == 0)
            all = 0;
        for (i = 0; i < W(0x14b64); i++) {
            target_021e0b74(t, i);
            if (*(s32 *)(t + i * 0x54 + 0x149bc) != 0)
                all = 0;
        }
        if (all) {
            s32 s = SPEED + 0x100;
            SPEED = s;
            if (s > 0x6000)
                SPEED = 0x6000;
        } else {
            Decay(t, 0x200, 0x1000);
        }
        if (TIME < 0xf0000)
            break;
        for (i = 0; i < W(0x14b64); i++) {
            if (*(s32 *)(t + i * 0x54 + 0x149bc) != 0) {
                W(0x14b88) = 0;
                t[0x14b8c] = 0;
            }
        }
        W(0x14964) = W(0x14964) + 1;
        for (i = 0; i < 6; i++) {
            target_0200ea20(t + 0x287c + i * 0x170, 0);
            target_0200ea20(t + 0x287c + (i + 6) * 0x170, 0);
            target_0200ea20(t + 0x287c + (i + 12) * 0x170, 0);
        }
        s32 n = W(0x14964);
        if (n >= 0x3f) {
            H(0x130d8) = (H(0x130d8) & ~0xc00) | 0x400;
            H(0x133b8) = (H(0x133b8) & ~0xc00) | 0x400;
            target_02009380(target_021a0ae4, target_021e6344, 0, 0);
            target_021e26e8(t);
            W(0x14960) = 0;
            W(0x14950) = 5;
            COMMIT();
        } else if (TABLE(n) == -1) {
            target_021e06b8(t, n);
            W(0x14950) = 4;
            COMMIT();
        } else {
            target_021e26e8(t);
            W(0x14950) = 1;
            COMMIT();
        }
        break;
    }
    case 5:
        Decay(t, 0x40, 0x100);
        if (W(0x14960) == 0 && TIME > 0x14000) {
            target_0200ea20(t + 0x12564, 1);
            target_0200aa6c(t + 0x1262c, 0x12);
            target_0200ea20(t + 0x126d4, 1);
            target_0200aa6c(t + 0x1279c, 0x14);
            target_0200ea20(t + 0x12844, 1);
            target_0200aa6c(t + 0x1290c, 0x14);
            W(0x14960) = 1;
        }
        if (W(0x14960) == 1 && TIME > 0x5a000) {
            if (t[0x14b8c] != 0) {
                target_021e14fc(t, 0x3a0001);
                if (target_021a4d24[0xca8] == 0) {
                    target_021a4d24[0xca8] = 1;
                    target_021cad24[0xb08] = 1;
                }
            } else {
                target_021e14fc(t, 0x3a0000);
            }
            target_0200aa2c(t + 0x1262c, 0x13);
            target_0200ea20(t + 0x126d4, 0);
            target_0200ea20(t + 0x12844, 0);
            W(0x14960) = 2;
        }
        if (W(0x14960) == 2 && TIME > 0x78000) {
            target_021e2aa8(t);
            W(0x14960) = 3;
        }
        if (TIME > 0xf0000) {
            W(0x14950) = 6;
            COMMIT();
        }
        break;
    case 6: {
        Decay(t, 0x40, 0x100);
        s32 r = target_0200c558(TIME >> 12, 1, 0xf0, 0x30000, 0);
        W(0x15084) = r;
        *(s32 *)(target_020c94f4 + 0x1f8) = r >> 12;
        if (TIME > 0xf0000) {
            target_021e26e8(t);
            W(0x14960) = 0;
            target_02009380(target_021a0ae4, target_021e635c, 0, 0);
            W(0x14950) = 7;
            COMMIT();
        }
        break;
    }
    case 7: {
        Decay(t, 0x40, 0x100);
        s32 r = target_0200c4b8(TIME >> 12, 1, 0xf0, 0x1f000, 0x23000);
        H(0x133da) = r >> 12;
        s32 idx = 0xd;
        if (r >= 0x22000)
            idx = 0xb;
        else if (r >= 0x20000)
            idx = 0xc;
        s32 q = target_02007eb0(0x24);
        target_02007a6c(target_021a0a6c + q * 0xc, target_021e637c, 0x1a0, idx << 5, 0x20);
        if (W(0x14960) == 0 && TIME > 0x14000) {
            target_0200ea20(t + 0x12564, 1);
            target_0200aa6c(t + 0x1262c, 0x12);
            target_0200ea20(t + 0x126d4, 1);
            target_0200aa6c(t + 0x1279c, 0x14);
            target_0200ea20(t + 0x12844, 1);
            target_0200aa6c(t + 0x1290c, 0x14);
            W(0x14960) = 1;
        }
        if (W(0x14960) == 1 && TIME > 0x5a000) {
            target_021e14fc(t, 0x3a0002);
            target_0200aa2c(t + 0x1262c, 0x13);
            target_0200ea20(t + 0x126d4, 0);
            target_0200ea20(t + 0x12844, 0);
            W(0x14960) = 2;
        }
        if (W(0x14960) == 2 && TIME > 0x78000) {
            target_021e2aa8(t);
            W(0x14960) = 3;
        }
        if (TIME > 0xf0000) {
            W(0x14950) = 8;
            COMMIT();
        }
        break;
    }
    case 9:
        break;
    case 8:
        if (TIME > 0x1e0000) {
            target_02005f8c(target_020ca010, 0x10);
            target_02012198(t + 0x146b4, 2, 0x10, 1, 1);
            Pos2 p;
            p.v[0] = *(s32 *)(target_021e5b20 + 0x38);
            p.v[1] = *(s32 *)(target_021e5b20 + 0x3c) - 0x70;
            *(Pos2 *)(t + 0x14768) = p;
            W(0x14950) = 9;
            COMMIT();
        }
        break;
    }

    target_021e22f8(t);
    target_021e18fc(t);
    VCALL(0x38);
    }
}
