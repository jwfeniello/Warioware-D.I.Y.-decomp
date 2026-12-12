/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadMicSamples main_02017914_usa_ReadMicSamples
#define InvalidateAndCopySamples target_02017a84
#define ReturnZero_02093934 target_02093934
#define GetSharedMicWord target_0209b2dc
#define MemFill32_0209561c target_0209561c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


struct Bits { u8 b0 : 1; u8 rest : 7; };
extern "C" int ReturnZero_02093934(void);
extern "C" u32 GetSharedMicWord(void);
extern "C" void MemFill32_0209561c(void *dst, int value, u32 size);
extern "C" void InvalidateAndCopySamples(u32 src, void *dst, u32 size);
extern "C" int _s32_div_f(int a, int b);

#pragma always_inline on
static inline int IsActive(u8 *self) {
    return ((Bits *)(self + 0x2c))->b0 && *(s32 *)(self + 0x10) == 3;
}
static inline u32 GetLast(void) {
    if (ReturnZero_02093934() != 0)
        return 0;
    return GetSharedMicWord();
}

extern "C" int ReadMicSamples(u8 *self, s16 *dst, u32 size) {
    if (size > *(u32 *)(self + 8))
        return 0;
    if ((u32)dst & 3)
        return 0;
    if (size & 3)
        return 0;
    if (((Bits *)(self + 0x2c))->b0) {
    switch (*(s32 *)(self + 0x10)) {
    case 3: {
    u32 last;
    if (ReturnZero_02093934() != 0)
        last = 0;
    else
        last = GetSharedMicWord();
    u32 base;
    if (last == 0 || last < (base = *(u32 *)(self + 4)) || last >= *(u32 *)(self + 8) + base) {
        MemFill32_0209561c(dst, 0, size);
        return 0;
    }
    u32 len = *(u32 *)(self + 8);
    u32 start = (last & ~3) - size;
    if (start < base) {
        u32 tail = base - start;
        InvalidateAndCopySamples(start + len, dst, tail);
        InvalidateAndCopySamples(*(u32 *)(self + 4), (u8 *)dst + tail, size - tail);
    } else {
        InvalidateAndCopySamples(start, dst, size);
    }
    int n = size >> 1;
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += dst[i];
    int avg = _s32_div_f(sum, n);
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
    }
    }
    return 0;
}
