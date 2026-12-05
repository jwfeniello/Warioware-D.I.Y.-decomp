typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" int target_02093934(void);
extern "C" u32 target_0209b2dc(void);
extern "C" void target_0209561c(void *dst, int value, u32 size);
extern "C" void target_02017a84(u32 src, void *dst, u32 size);
extern "C" int target_020b3f68(int a, int b);

extern "C" int main_02017914_usa_ReadMicSamples(u8 *self, s16 *dst, u32 size) {
    if (size > *(u32 *)(self + 8))
        return 0;
    if ((u32)dst & 3)
        return 0;
    if (size & 3)
        return 0;
    if (!(self[0x2c] & 1) || *(s32 *)(self + 0x10) != 3)
        return 0;
    u32 last;
    if (target_02093934() != 0)
        last = 0;
    else
        last = target_0209b2dc();
    u32 base = *(u32 *)(self + 4);
    if (last == 0 || last < base || last >= base + *(u32 *)(self + 8)) {
        target_0209561c(dst, 0, size);
        return 0;
    }
    u32 len = *(u32 *)(self + 8);
    u32 start = (last & ~3) - size;
    if (start < base) {
        u32 tail = base - start;
        target_02017a84(start + len, dst, tail);
        target_02017a84(*(u32 *)(self + 4), (u8 *)dst + tail, size - tail);
    } else {
        target_02017a84(start, dst, size);
    }
    int n = size >> 1;
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += dst[i];
    int avg = target_020b3f68(sum, n);
    for (int i = 0; i < n; i++) {
        int v = dst[i] - avg;
        if (v > 0x7fff)
            v = 0x7fff;
        if (v < -0x8000)
            v = -0x8000;
        dst[i] = v;
    }
    return 1;
}
