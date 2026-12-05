typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" u8 target_021a2b5d[];
extern "C" u8 target_021a2b71[];
extern "C" u8 target_020c97d8[];
extern "C" u8 target_021ea6c4[];
extern "C" s32 target_021e7c00(void *a);
extern "C" s32 target_0208f6d8(s32 a, s32 b);
extern "C" s32 target_021ea4b8(void *p, s32 mode);
extern "C" void target_021e8618(void *p, void *obj);
extern "C" void target_02005bbc(void *a, s32 b);
extern "C" void target_02005be0(void *a, s32 b);
extern "C" void target_0200e814(void *obj);
extern "C" s32 target_0200eeec(void *obj);
extern "C" void target_021e4eb4(void *p, void *obj, s32 a, s32 b, s32 c);
extern "C" void target_021de8ec(void *a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

struct Obj;
struct ObjVt {
    void *slots[7];
    void (*fn1c)(Obj *self);
};
struct Obj {
    ObjVt *vt;
};

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))
#define SH(x) (*(s16 *)(x))
#define S(x) (*(s32 *)(x))

#define SET_TILT(p, val)                                         \
    do {                                                         \
        S(p + 0x2b54) = (val);                                   \
        s32 a_ = SH(p + 0x23ad2) + 4;                            \
        if (a_ < 0) {                                            \
            a_ = -a_;                                            \
        }                                                        \
        H(p + 0x2b6c) = (u16)(a_ / 32);                          \
        target_021e8618(p, p + 0x23abc);                         \
        target_02005bbc(p + 0x128, 0x2e);                        \
    } while (0)

#define SHOW(p, obj, idx, kind, sel)                                         \
    do {                                                                     \
        s32 o_;                                                              \
        if ((sel) == 0) {                                                    \
            o_ = 0x24e0;                                                     \
        } else if ((sel) == 1) {                                             \
            o_ = 0x24f8;                                                     \
        } else if ((sel) == 2) {                                             \
            o_ = 0x2518;                                                     \
        } else {                                                             \
            break;                                                           \
        }                                                                    \
        target_021de8ec(p + 0x3160, 0x14, 4, S(p + (idx) * 4 + o_), 8, 4, 6, kind); \
    } while (0)

extern "C" void ov004_021e8f48_usa_Function(u8 *p, Obj *obj)
{
    u8 *o = (u8 *)obj;
    u8 mode = B(target_021a2b5d);
    if (B(p + 0x2b49) == 1) {
        H(o + 0x16) = (u16)(target_021e7c00(target_020c97d8) - H(p + 0x2b58) + H(p + 0x2b5a));
        s32 y = SH(o + 0x16);
        if (y < 0x32) {
            H(o + 0x16) = 0x32;
        } else {
            s32 m = H(p + 0x2b5c) + 0x32;
            if (m < y) {
                H(o + 0x16) = (u16)m;
            }
        }
        s32 num = B(p + 0x2b3e) - 4;
        s32 den = H(p + 0x2b5c);
        s32 f = 0;
        if (den != 0) {
            f = target_0208f6d8(num << 5, den);
        }
        s32 prod = f * (SH(o + 0x16) - 0x32);
        s32 r = target_021ea4b8(p, mode);
        H(p + 0x23ad2) = (u16)((s16)(-4 - (prod >> 12)) + ((s32)((u32)r << 21) >> 16));
        s32 w = SH(p + 0x23ad2);
        if (w <= -0x24) {
            SET_TILT(p, 1);
        } else if (w >= 0x1c) {
            SET_TILT(p, 2);
        } else {
            target_02005be0(p + 0x128, 0);
        }
        target_0200e814(p + 0x23abc);
    } else {
        s32 r = target_021ea4b8(p, mode);
        s32 d = (r << 5) - target_0200eeec(p + 0x23abc) - 4;
        u8 c = B(p + 0x2b3f);
        s32 f = 0;
        if (c != 0) {
            f = target_0208f6d8(H(p + 0x2b5c), c << 5);
        }
        H(p + 0x187b6) = (u16)(((d * f) >> 12) + 0x32);
    }
    u8 lim[3];
    lim[0] = target_021ea6c4[3];
    lim[1] = target_021ea6c4[4];
    lim[2] = target_021ea6c4[5];
    s32 idx = target_021ea4b8(p, mode);
    u8 m2 = B(target_021a2b5d);
    u8 sel = B(target_021a2b71);
    if (m2 == 4) {
        if (target_0200eeec(p + 0x23abc) > -4 && S(p + 0x2b4c) != 1) {
            if (idx != 0) {
                if (SH(p + 0x2b40) >= -1) {
                    target_021e4eb4(p, p + 0x1a5d0, idx, 0, 1);
                    SHOW(p, obj, idx - 1, 1, sel);
                } else {
                    target_021e4eb4(p, p + 0x1a5d0, idx, 0, 0);
                }
            }
            S(p + 0x2b4c) = 1;
        } else if (target_0200eeec(p + 0x23abc) <= -4 && S(p + 0x2b4c) != 2) {
            if (idx != lim[sel] - 4) {
                if (SH(p + 0x2b40) >= 4) {
                    target_021e4eb4(p, p + 0x1ad00, idx + 5, 0, 1);
                    SHOW(p, obj, idx + 4, 0x15, sel);
                } else {
                    target_021e4eb4(p, p + 0x1ad00, idx + 5, 0, 0);
                }
            }
            S(p + 0x2b4c) = 2;
        }
    }
    obj->vt->fn1c(obj);
}
