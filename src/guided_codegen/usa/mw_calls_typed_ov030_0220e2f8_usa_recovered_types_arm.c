/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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

struct Data_func_ov030_0220e2f8_arg0 {
    u8 padding_0[3339];
    u8 field_d0b;
    u8 padding_d0c[5];
    u8 field_d11;
    u8 padding_d12[3];
    u8 field_d15;
};
u8 target_0220dae0(s32);

u8 ov030_0220e2f8_usa_recovered_types(struct Data_func_ov030_0220e2f8_arg0 *arg0) {
    u8 temp_r2;

    arg0->field_d15 = 0;
    temp_r2 = arg0->field_d0b;
    ((struct { unsigned char pad:4; unsigned char count:4; } *)&arg0->field_d0b)->count++;
    target_0220dae0(0);
    arg0->field_d11 = 1;
    return 3U;
}
