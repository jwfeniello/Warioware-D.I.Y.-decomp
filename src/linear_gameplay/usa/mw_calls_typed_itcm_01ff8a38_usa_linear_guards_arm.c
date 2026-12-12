/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetCanvasPixel itcm_01ff8a38_usa_linear_guards
#define GetTilePixelAddress target_020080c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


extern s32 GetTilePixelAddress(void *, s32, s32);

s32 GetCanvasPixel(void * arg0, s32 arg1, s32 arg2) {
    u32 value0;
    u32 value1;
    u32 value2;
    u32 value3;
    s32 result4;
    u16 value5;
    u8 value6;
    u8 value7;
    value0 = *(u32 *)((((u32)arg0) + 0x18));
    if (((s32)(arg1) < (s32)(value0))) {
        return 0;
    }
    value1 = *(u32 *)((((u32)arg0) + 0x1c));
    if (((s32)(arg1) >= (s32)(value1))) {
        return 0;
    }
    value2 = *(u32 *)((((u32)arg0) + 0x20));
    if (((s32)(arg2) < (s32)(value2))) {
        return 0;
    }
    value3 = *(u32 *)((((u32)arg0) + 0x24));
    if (((s32)(arg2) >= (s32)(value3))) {
        return 0;
    }
    result4 = GetTilePixelAddress((void *)(((u32)arg0)), arg1, arg2);
    value5 = *(u16 *)((((u32)arg0) + 0x14));
    if (((u32)(value5) == (u32)(0))) {
        value6 = *(u8 *)(result4);
        if (((u32)((arg1 & 1)) != (u32)(0))) {
        } else {
        }
        return (((u32)((arg1 & 1)) != (u32)(0)) ? ((s32)(value6) >> 4) : (value6 & 0xfu));
    }
    value7 = *(u8 *)(result4);
    return value7;
}

