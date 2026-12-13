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
M2C_UNK target_02219ccc();
M2C_UNK target_022462bc();
extern s32 target_02024a88();
extern void **target_021a3838;

void main_02024f80_eur_m2c(u8 *arg0, u32 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0x7C) == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020c68(0x192D);
    }
    target_02219ccc((arg1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x7C));
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 3) = 1;
}

void main_02024988_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        target_02020c68(0x1780);
    }
    if (M2C_FIELD(arg0, s32 *, 0x78) == 0) {
        target_02020c68(0x1781);
    }
    target_022462bc(M2C_FIELD(arg0, s32 *, 0x78));
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 3) = 1;
}

void main_020257d8_eur_m2c(s32 arg0, s32 arg1) {
    void *temp_r4;

    temp_r4 = *target_021a3838;
    if (temp_r4 == NULL) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        return;
    }
    if (temp_r4 == NULL) {
        target_02020c68(0x1BF2);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        target_02020c68(0x1BF3);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        target_02020c68(0x1BF4);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        target_02020c68(0x1BF5);
    }
    M2C_FIELD(temp_r4, u8 *, 0xFDE) = 1U;
    M2C_FIELD(temp_r4, s32 *, 0xFE0) = arg0;
    M2C_FIELD(temp_r4, s32 *, 0xFE4) = arg1;
}

void main_020256ec_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFDD) != 0) {
        target_02020c68(0x1BAD);
    }
    if (M2C_FIELD(arg0, u8 *, 0xFC7) != 0) {
        target_02020c68(0x1BAE);
    }
    M2C_FIELD(arg0, u8 *, 0xFDD) = 1U;
    M2C_FIELD(arg0, s8 *, 0xFDE) = 0;
    M2C_FIELD(arg0, s32 *, 0xFE0) = 4;
    M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
}

s32 main_02024c7c_eur_m2c(void *arg0, u32 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0x7C) == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        target_02020c68(0x1883);
    }
    if (target_02024a88((arg1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x7C)) & 1) {
        return 1;
    }
    return 0;
}

void main_02025778_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFE8) != 0) {
        target_02020c68(0x1BC6);
    }
    M2C_FIELD(arg0, u8 *, 0xFE8) = 1U;
    M2C_FIELD(arg0, s8 *, 0xFE9) = 0;
}

void main_02025884_eur_m2c(void) {
    void *temp_r4;

    temp_r4 = *target_021a3838;
    if (temp_r4 == NULL) {
        target_02020c68(0x1C06);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        target_02020c68(0x1C07);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE8) == 0) {
        target_02020c68(0x1C08);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE9) != 0) {
        target_02020c68(0x1C09);
    }
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, u8 *, 0xFE9) = 1U;
    }
}

void main_02025744_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFDD) == 0) {
        target_02020c68(0x1BBB);
    }
    M2C_FIELD(arg0, u8 *, 0xFDD) = 0U;
    M2C_FIELD(arg0, s8 *, 0xFC7) = 1;
}

void main_020257ac_eur_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFE8) == 0) {
        target_02020c68(0x1BD1);
    }
    M2C_FIELD(arg0, u8 *, 0xFE8) = 0U;
}

