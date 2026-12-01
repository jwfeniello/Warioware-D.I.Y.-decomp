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


 target_02095568();
u32 target_0202d690();
u32 target_0202dcec();

s32 main_0202e54c_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_0202dcec(target_0202d690((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + (arg3 * 8), 0x34, 2), 0U, 2U) == 2) {
        return 1;
    }
    return 0;
}

void main_0202e5d4_usa_m2c(s32 arg0, s32 arg1, u8 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 < 4) {
        M2C_FIELD(((arg1 * 0x1C) + arg0), u8 *, 0x15) = arg2;
    }
}

void main_0202e7e4_usa_m2c(s32 arg0) {
    target_02095568(0, arg0 + 0xBB89, 0x2EE0);
}

s32 main_0202e58c_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_0202dcec(target_0202d690((arg3 * 0xC) + ((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + 0x30), 0x44, 2), 0U, 2U) == 2) {
        return 1;
    }
    return 0;
}

s32 main_0202e504_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_0202dcec(target_0202d690((arg3 * 0xC) + ((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + 0x30), 0x44, 2), 0U, 2U) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0202e4c4_usa_m2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (target_0202dcec(target_0202d690((arg2 * 0x78) + ((arg1 * 0x2D0) + arg0) + (arg3 * 8), 0x34, 2), 0U, 2U) != 0) {
        return 1;
    }
    return 0;
}

