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


 target_0200ef78();
 target_0202c1a4();
 target_0203d8a4();
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2d24;
s16 target_0202a41c();
s32 target_020b3f68();

s32 main_02040094_usa_m2c(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u16 *, 0x999C) == target_0202a41c(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), arg1)) {
        return 1;
    }
    return 0;
}

void main_02040598_usa_m2c(s32 arg0, void *arg1) {
    target_0200ef78(arg1, arg0 + 0x9534);
}

void main_0203d88c_usa_m2c(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    M2C_FIELD(arg0, s32 *, 0xD8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xDC) = arg2;
    M2C_FIELD(arg0, s16 *, 0xE0) = arg3;
    target_0203d8a4();
}

void main_020402b8_usa_m2c(void) {
    target_0202c1a4(&target_021a2d24, &target_021a5d24);
}

s16 main_02040340_usa_m2c(void *arg0, u8 arg1, s32 arg2) {
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x9998)) {
        return 0x22;
    }
    return (s16) ((target_020b3f68(arg1, 6) * 0x22) + 0x51);
}

u8 main_020400c8_usa_m2c(void) {
    return M2C_FIELD(&target_021cad24, u8 *, 0xB08);
}

s32 main_02040060_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0x999C) == target_0202a41c(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), 0x5A)) {
        return 1;
    }
    return 0;
}

s32 main_02040038_usa_m2c(void *arg0) {
    if (target_0202a41c(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), 0x5A) != 0) {
        return 1;
    }
    return 0;
}

void main_0203e654_usa_m2c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

s32 main_020400d8_usa_m2c(s32 arg0, s32 arg1) {
    if (((u32) (M2C_FIELD(((arg1 * 0x174) + arg0), u8 *, 0x25A) << 0x1F) >> 0x1F) != 0) {
        return 1;
    }
    return 0;
}

