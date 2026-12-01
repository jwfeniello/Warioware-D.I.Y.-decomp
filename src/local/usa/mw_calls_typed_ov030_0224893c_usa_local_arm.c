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




s32 ov030_0224893c_usa_local(s8 *arg0, s32 arg1) {
    s32 temp_r1;
    s32 temp_r3;
    s32 var_r1;
    s32 var_r2;

    if (arg1 == 0x20) {
        M2C_FIELD(arg0, s8 *, 0) = 0x2B;
        return 1;
    }
    if (((arg1 >= 0x30) && (arg1 <= 0x39)) || ((arg1 >= 0x41) && (arg1 <= 0x5A)) || ((arg1 >= 0x61) && (arg1 <= 0x7A))) {
        M2C_FIELD(arg0, s8 *, 0) = (s8) arg1;
        return 1;
    }
    temp_r3 = (arg1 >> 4) & 0xF;
    M2C_FIELD(arg0, s8 *, 0) = 0x25;
    if (temp_r3 < 0xA) {
        var_r2 = temp_r3 + 0x30;
    } else {
        var_r2 = temp_r3 + 0x37;
    }
    temp_r1 = arg1 & 0xF;
    M2C_FIELD(arg0, s8 *, 1) = var_r2;
    if (temp_r1 < 0xA) {
        var_r1 = temp_r1 + 0x30;
    } else {
        var_r1 = temp_r1 + 0x37;
    }
    M2C_FIELD(arg0, s8 *, 2) = var_r1;
    return 3;
}

