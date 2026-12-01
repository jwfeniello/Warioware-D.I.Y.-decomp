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


M2C_UNK target_02020c68();
s32 target_02022fd8();
s32 target_02023204();
s32 target_02216714();

void main_02023ab0_eur_m2c(u8 *arg0, s32 arg1) {
    if ((arg1 != 4) && (arg1 != 5)) {
        target_02020c68(0x1125);
    }
    if (target_02216714(0) == 0) {
        M2C_FIELD(arg0, s32 *, 0xF88) = arg1;
    }
}

void main_02023a7c_eur_m2c(u8 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, s32 *, 0xF84) != 0) {
        target_02020c68(0x1113);
    }
    if (M2C_FIELD(arg0, s32 *, 0xF84) == 0) {
        M2C_FIELD(arg0, s32 *, 0xF84) = arg1;
    }
}

void main_020235b0_eur_m2c(u8 *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, s32 *, 0xF78) != 0) {
        target_02020c68(0xEE7);
    }
    if ((arg2 != 3) && (arg2 != M2C_FIELD(arg0, s32 *, 0xF20))) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xF61) = 1;
    if (arg1 != 0) {
        M2C_FIELD(arg0, s8 *, 0xF62) = 1;
    }
}

void main_02022f40_eur_m2c(u8 *arg0) {
    if (*arg0 == 0) {
        target_02020c68(0xC64);
    }
    if (target_02022fd8(arg0) == 0) {
        target_02020c68(0xC66);
    }
    if (target_02022fd8(arg0) == 0) {
        return;
    }
    target_02023204(arg0, 1);
}

void main_02022f9c_eur_m2c(u8 *arg0) {
    if (*arg0 == 0) {
        target_02020c68(0xC70);
    }
    if (target_02022fd8(arg0) != 0) {
        return;
    }
    target_02023204(arg0, 0);
}

