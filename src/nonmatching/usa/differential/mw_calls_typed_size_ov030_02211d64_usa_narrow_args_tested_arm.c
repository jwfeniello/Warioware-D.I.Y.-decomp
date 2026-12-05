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

struct Data_func_ov030_02211d64_arg0 {
    u8 padding_0[4112];
    u32 field_1010;
};
extern M2C_UNK target_0224f5f0;

s32 ov030_02211d64_usa_narrow_args(struct Data_func_ov030_02211d64_arg0 *arg0, s8 *arg1, s32 arg2) {
    s32 temp_r0;

    if (arg2 == 0) {
        return 0;
    }
    temp_r0 = ((s32 (*)(M2C_UNK *, s32)) arg0->field_1010)(&target_0224f5f0, arg2);
    M2C_FIELD(arg1, s32 *, 0) = temp_r0;
    if (temp_r0 == 0) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 4) = temp_r0;
    M2C_FIELD(arg1, s32 *, 0xC) = arg2;
    M2C_FIELD(arg1, s32 *, 8) = (s32) (M2C_FIELD(arg1, s32 *, 0) + arg2);
    return 1;
}

