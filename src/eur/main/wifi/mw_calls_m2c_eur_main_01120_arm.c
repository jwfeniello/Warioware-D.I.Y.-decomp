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
M2C_UNK target_020962fc();

void main_020262e8_eur_m2c(M2C_UNK *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);

    if (M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC) == NULL) {
        target_02020c68(0x20BD);
    }
    if (arg1 == 0) {
        target_02020c68(0x20BE);
    }
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC);
    if ((temp_r1 != NULL) && (arg1 != 0)) {
        temp_r1(arg1);
    }
}

void main_020261a0_eur_m2c(s32 arg0, s32 arg1, void *arg2) {
    if (arg2 == NULL) {
        target_02020c68(0x1E7A);
    }
    if (arg0 == 0) {
        return;
    }
    if (M2C_FIELD(arg2, s32 *, 0x103C) != arg1) {
        target_02020c68(0x1E7F);
    }
    target_020962fc(arg0, M2C_FIELD(arg2, s32 *, 0x1038), arg1);
}

s32 main_020265a4_eur_m2c(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31A8) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

s32 main_02026578_eur_m2c(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31A7) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

s32 main_02026278_eur_m2c(M2C_UNK *arg0, M2C_UNK arg1) {
    s32 (*temp_r1)(M2C_UNK);
    s32 var_r4;

    var_r4 = 0;
    if (M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8) == NULL) {
        target_02020c68(0x20AD);
    }
    temp_r1 = M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8);
    if (temp_r1 != NULL) {
        var_r4 = temp_r1(arg1);
    }
    if (var_r4 == 0) {
        target_02020c68(0x20B1);
    }
    if (var_r4 & 0x1F) {
        target_02020c68(0x20B2);
    }
    return var_r4;
}

void main_0202615c_eur_m2c(s32 arg0, void **arg1, void *arg2) {
    if (arg2 == NULL) {
        target_02020c68(0x1E64);
    }
    if (arg0 != 1) {
        return;
    }
    M2C_FIELD(arg2, s32 *, 0x1030) = (s32) M2C_FIELD(*arg1, s32 *, 8);
    M2C_FIELD(arg2, s8 *, 0x1034) = 1;
}

