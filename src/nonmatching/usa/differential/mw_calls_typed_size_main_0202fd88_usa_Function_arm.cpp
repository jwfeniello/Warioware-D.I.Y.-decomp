typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern "C" {
s32 target_02031458(u8 *obj, s32 a, s32 b);
s32 target_02030fec(u8 *obj, s32 a);
s32 target_0203127c(u8 *obj, s32 a);
void target_020955c4(void *src, void *dst, u32 size, void *x);
}

#define SLOT(obj, a, b, c) ((obj)[(a) * 0x88 + (b) * 0x1c + (c) + 0xb11b])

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
    n = target_0203127c(dst, a);
    target_020955c4(src + 0x3104 + SLOT(src, a, b, c) * 0x80, dst + 0x3104 + SLOT(dst, a, b, c) * 0x80,
                    n << 7, dst + 0x3104);
    return 1;
}
