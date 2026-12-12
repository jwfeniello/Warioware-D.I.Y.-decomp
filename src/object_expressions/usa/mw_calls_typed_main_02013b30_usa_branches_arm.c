/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepCanvasPatternLineRow main_02013b30_usa_branches
#define DrawCanvasPatternLine target_02013320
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


extern s32 DrawCanvasPatternLine();

s32 StepCanvasPatternLineRow(void *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_r2 <= (s32) M2C_FIELD(arg0, s32 *, 0x38)) {
        temp_r1 = M2C_FIELD(arg0, s32 *, 0x3C);
        temp_r2_2 = temp_r2 + temp_r1;
        DrawCanvasPatternLine(arg0, M2C_FIELD(arg0, s32 *, 0x2C), temp_r2_2, M2C_FIELD(arg0, s32 *, 0x34), temp_r2_2);
    } else {
        temp_r1 = M2C_FIELD(arg0, s32 *, 0x3C);
        temp_r2_3 = temp_r2 - temp_r1;
        DrawCanvasPatternLine(arg0, M2C_FIELD(arg0, s32 *, 0x2C), temp_r2_3, M2C_FIELD(arg0, s32 *, 0x34), temp_r2_3);
    }
    temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x3C);
    if (temp_r1_2 == M2C_FIELD(arg0, s32 *, 0x44)) {
        return 1;
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (temp_r1_2 + 1);
    return 0;
}

