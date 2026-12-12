/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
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


extern u32 strncmp(u32, u32, u32);
extern u32 target_0220c9b8(u32);
extern u8 target_0224bc2c[];

s32 ov030_0220db74_usa_recovered_types(s32 arg0) {
    u32 result0;
    u8 value1;
    u32 result2;
    result0 = target_0220c9b8(0x10u);
    value1 = ((struct { unsigned char mode:4; unsigned char unused:4; } *)(result0 + 0xd0c))->mode;
    if (((u32)(value1) != (u32)(0))) {
    }
    if ((!(((u32)(value1) != (u32)(0))) || ((u32)(value1) == (u32)(6)))) {
        result2 = strncmp((arg0 + 0xc), ((u32)target_0224bc2c), 8);
        if (((u32)(result2) == (u32)(0))) {
            return 8;
        }
    }
    return 0;
}
