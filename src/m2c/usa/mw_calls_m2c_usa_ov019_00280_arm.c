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


 target_02206530();
 target_022065a0();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
s32 target_0202dde8();
s32 target_0202de40();
s32 target_0202e54c();

void ov019_02204444_usa_m2c(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 2;
}

void ov019_022043e8_usa_m2c(void) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0xC;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x4C) = 1;
}

s32 ov019_02206380_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = target_0202de40((M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x78) + ((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89)));
    if ((temp_r0 <= 6) && (arg1 == (temp_r0 + 6))) {
        return 1;
    }
    return 0;
}

s32 ov019_02206328_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = target_0202dde8((M2C_FIELD(arg0, s32 *, 0x2B76C) * 0x78) + ((M2C_FIELD(arg0, s32 *, 0x2B768) * 0x2D0) + (M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89)));
    if ((temp_r0 < 6) && (arg1 == temp_r0)) {
        return 1;
    }
    return 0;
}

s32 ov019_02206610_usa_m2c(void) {
    if ((target_021a2c24 == 4) && (target_0202e54c(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + 0xBB89) != 0)) {
        return 1;
    }
    return 0;
}

void ov019_02206510_usa_m2c(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 < 6) {
        target_02206530();
        return;
    }
    target_022065a0(arg0, arg1, arg2, arg3 - 6);
}

