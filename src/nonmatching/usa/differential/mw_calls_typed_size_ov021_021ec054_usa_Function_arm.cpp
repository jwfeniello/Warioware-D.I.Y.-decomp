typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
int target_020b3f68(int num, int den);
void target_0200ea20(void *obj, int on);
void target_0200aa2c(void *anim, int id);
void target_01ff87cc(void *p, int id, int a);
void target_02008fac(void *ctx, int a, void *data);
void target_0200906c(void *ctx, int a, int b, int c, int d, void *data, int e, int g);
void target_02005b84(void *p, int v);
void target_021ece94(void *o);
void target_021ed0b4(void *o, void *p, int d);
void target_021ed220(void *o, int v);
void target_021ed160(void *o, int d);
int target_0208f6e8(int v);

extern s32 target_021ed34c[];
extern u8 target_020c94f4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b48[];
extern s16 target_020ba9c0[];
}

#define O32(off) (*(s32 *)(o + (off)))
#define S16(off) (*(s16 *)(o + (off)))
#define STAGE O32(0x461a0)
#define G32(off) (*(s32 *)(target_020c94f4 + (off)))
#define ON(off, v) target_0200ea20(o + (off), v)

extern "C" int ov021_021ec054_usa_Function(u8 *o, s32 t)
{
    s32 f = t >> 12;
    s32 ang = 0;
    s32 scale = 0x1000;
    s32 st = STAGE;
    s32 d;
    s32 x;
    s32 a;

    if (target_021ed34c[st] <= f && st < 6) {
        STAGE = st + 1;
        switch (st + 1) {
        case 1:
            ON(0x42898, 0);
            ON(0x42a08, 1);
            ON(0x42b78, 1);
            ON(0x42ce8, 1);
            G32(0x138) &= ~8;
            target_01ff87cc(o + 0x4232c, 0x16, 0);
            target_02008fac(target_021a0af8, 0, o + 0x423f4);
            target_01ff87cc(o + 0x42354, 0x17, 0);
            target_02008fac(target_021a0b0c, 0, o + 0x42408);
            target_01ff87cc(o + 0x4237c, 0x26, 0);
            target_02008fac(target_021a0b48, 0, o + 0x4241c);
            break;
        case 2:
            target_0200aa2c(o + 0x42ad0, 6);
            ON(0x42b78, 0);
            target_0200aa2c(o + 0x42db0, 7);
            S16(0x42cfc) = 0x7d;
            S16(0x42cfe) = 0x40;
            ON(0x42e58, 1);
            break;
        case 3:
            ON(0x42a08, 0);
            ON(0x42b78, 0);
            ON(0x42ce8, 0);
            ON(0x42e58, 0);
            target_01ff87cc(o + 0x423a4, 0x16, 0);
            target_0200906c(target_021a0af8, 0, 0, 0x20, 0x21, o + 0x42430, 0, 0x19);
            target_01ff87cc(o + 0x423a4, 0x26, 0);
            target_02008fac(target_021a0b48, 0, o + 0x42430);
            break;
        case 4:
            target_02005b84(o + 0x411c8, 0x1bd);
            ON(0x42fc8, 1);
            break;
        case 5:
            ON(0x42fc8, 0);
            target_021ece94(o);
            break;
        }
    }

    st = STAGE;
    d = st != 0 ? f - target_021ed34c[st - 1] : f;
    switch (st) {
    case 0:
        if (d <= 0x1e) {
            ON(0x42898, 1);
            scale = d * -0xf5 + 0xcc + 0x2c00;
            ang = (d * -0x14db + 0x271c7) % 0x10000;
        } else if (d <= 0x24) {
            scale = (d - 0x1e) * 0xcc + 0x1000;
        } else if (f <= 0x2a) {
            scale = 0x14cc - (d - 0x24) * 0xcc;
            if (scale < 0x1000)
                scale = 0x1000;
        }
        target_0200aa2c(o + 0x42ad0, 3);
        target_0200aa2c(o + 0x42c40, 4);
        target_0200aa2c(o + 0x42db0, 5);
        break;
    case 3: {
        s32 v = 0x60 - d / 2;
        G32(0x1f0) = v;
        if (v < 0)
            G32(0x1f0) = 0;
        G32(0xc8) = G32(0x1f0);
        break;
    }
    case 4:
        target_021ed0b4(o, o + 0x42fc8, d);
        break;
    case 5:
        target_021ed220(o, 0x10 - d / 2);
        break;
    case 6:
        target_021ed160(o, d);
        break;
    }

    S16(0x428ae) = (s16)(0x87 - target_020b3f68(f, 0x18));
    x = target_0208f6e8(scale % 0x10000);
    a = (ang >> 4) * 2;
    G32(0x1bc) = target_020ba9c0[a + 1] * x >> 12;
    G32(0x1c0) = target_020ba9c0[a] * x >> 12;
    G32(0x1c4) = -G32(0x1c0);
    G32(0x1c8) = G32(0x1bc);
    return f > 0x384;
}
