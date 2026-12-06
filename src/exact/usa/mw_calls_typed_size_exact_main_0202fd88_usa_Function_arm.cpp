typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
s32 target_02031458(u8 *obj, s32 a, s32 b);
s32 target_02030fec(u8 *obj, s32 a);
s32 target_0203127c(u8 *obj, s32 a);
void target_020955c4(void *src, void *dst, u32 size);
}

struct Grp { u8 r[4][0x1c]; u8 pad[0x18]; };
struct Obj { u8 pad0[0x3104]; u8 data[0x100][0x80]; u8 pad1[0xb11b - 0x3104 - 0x8000]; Grp grp[15]; };
#define SLOT(obj, a, b, c) ((obj + (a) * 0x88 + (b) * 0x1c + (c))[0xb11b])

#pragma always_inline on
static inline void CopyData(Obj *s, Obj *d, s32 si, s32 di, s32 n) {
    target_020955c4(s->data[si], d->data[di], n);
}

extern "C" s32 main_0202fd88_usa_Function(u8 *dst, u8 *src, s32 a, s32 b, s32 c) {
    s32 n;
    if (src == 0) {
        return 0;
    }
    if (a < 0 || a >= 0xf) {
        return 0;
    }
    if (b < 0 || b >= 4) {
        return 0;
    }
    if (c < 0 || c >= 4) {
        return 0;
    }
    if (target_02031458(dst, a, b) <= c) {
        return 0;
    }
    if (target_02031458(src, a, b) <= c) {
        return 0;
    }
    target_02030fec(dst, a);
    n = target_0203127c(dst, a) << 7;
    {
        u8 si = SLOT(src, a, b, c);
        u8 di = SLOT(dst, a, b, c);
        target_020955c4(src + 0x3104 + si * 0x80, dst + 0x3104 + di * 0x80, n);
    }
    return 1;
}
