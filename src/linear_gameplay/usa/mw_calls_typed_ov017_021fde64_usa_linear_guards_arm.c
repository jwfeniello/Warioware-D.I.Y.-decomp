/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderResizedFramePreview_021fde64 ov017_021fde64_usa_linear_guards
#define RenderResizedAnimationFrames target_021fdd2c
#define GetObjectAnimationByte target_02030fec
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


extern s32 GetObjectAnimationByte(s32, u32);
extern u8 target_021a2ba4[];
extern u8 target_021cad24[];
extern void RenderResizedAnimationFrames(void *, s32, s32, s32);

void RenderResizedFramePreview_021fde64(void * arg0, s32 arg1) {
    u32 value0;
    u32 value1;
    s32 result2;
    s16 value3;
    s16 value4;
    s16 value5;
    s16 value6;
    value0 = *(u32 *)((((u32)target_021cad24) + 0xb2c));
    value1 = *(u32 *)(((u32)target_021a2ba4));
    result2 = GetObjectAnimationByte(value0, value1);
    if (((u32)(arg1) == (u32)(result2))) {
        RenderResizedAnimationFrames((void *)(((u32)arg0)), arg1, 0, 0);
        return;
    }
    if (((s32)(arg1) < (s32)(result2))) {
        value3 = *(s16 *)((((u32)arg0) + 0x8e18));
        value4 = *(s16 *)((((u32)arg0) + 0x8e1a));
        RenderResizedAnimationFrames((void *)(((u32)arg0)), arg1, ((0x20u - ((result2 + 0x1) << 3)) - value3), ((0x20u - ((result2 + 0x1) << 3)) - value4));
        return;
    }
    value5 = *(s16 *)((((u32)arg0) + 0x8e18));
    value6 = *(s16 *)((((u32)arg0) + 0x8e1a));
    RenderResizedAnimationFrames((void *)(((u32)arg0)), arg1, ((0x20u - ((result2 + 0x1) << 3)) + value5), ((0x20u - ((result2 + 0x1) << 3)) + value6));
    return;
}

