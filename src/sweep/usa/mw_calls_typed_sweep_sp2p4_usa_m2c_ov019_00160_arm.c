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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_01ff82f0();
 target_01ff87cc();
 target_01ff87fc();
 target_0200d49c();
 target_02095540();
 target_021fd270();
s32 target_0200aa84();
s32 target_02012d44();
s32 target_0202d690();
u32 target_021e389c();

void ov019_021f697c_usa_m2c_sweep_sp2p4_volatile(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;
    s32 temp_r9;

    target_01ff82f0(arg0 + 0x25A0, 0x1C, arg4);
    temp_r4 = VOL_FIELD(arg0, s32 *, 0x25A8);
    temp_r9 = VOL_FIELD(arg0, s32 *, 0x25A4);
    target_02095540(target_02012d44(arg0 + 0x2578, 0, arg3 * 8), temp_r9, temp_r4);
    target_01ff87cc(arg0 + 0x25A0, arg1, arg2 << 5);
}

void ov019_021f69e8_usa_m2c_sweep_sp2p4_volatile(void *arg0, M2C_UNK arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;
    s32 temp_r9;

    target_01ff82f0(arg0 + 0x25C8, 0x1C, arg4);
    temp_r4 = VOL_FIELD(arg0, s32 *, 0x25D0);
    temp_r9 = VOL_FIELD(arg0, s32 *, 0x25CC);
    target_02095540(target_02012d44(arg0 + 0x2578, 0, arg3 * 8), temp_r9, temp_r4);
    target_01ff87cc(arg0 + 0x25C8, arg1, arg2 << 5);
}

void ov019_021f73c0_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, 0x1180, target_0200aa84(((void *)arg0) + 0xF158) << 7, 0x280);
    M2C_FIELD(arg0, u8 *, 0xF0BC) = (u8) ((M2C_FIELD(arg0, u8 *, 0xF0BC) & ~1) | 1);
}

void ov019_021f7418_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, 0x1400, target_0200aa84(((void *)arg0) + 0xF158) << 7, 0x280);
    M2C_FIELD(arg0, u8 *, 0xF0BC) = (u8) ((M2C_FIELD(arg0, u8 *, 0xF0BC) & ~1) | 1);
}

void ov019_021f7470_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    u32 temp_r5;

    temp_r5 = target_021e389c(target_0202d690((s32) (((void *)arg0) + 0x2B770 + (M2C_FIELD(arg0, s32 *, 0x2B7E8) * 8)), 0, 4), 0, 6);
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, (temp_r5 + 8) * 0x280, target_0200aa84(((void *)arg0) + 0xEFE8) << 7, 0x280);
    target_021fd270(arg0, 1, 2);
    target_0200d49c(((void *)arg0) + 0xEF44);
    M2C_FIELD(arg0, u8 *, 0xEF4C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xEF4C) & ~1) | 1);
}

void ov019_021f750c_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    u32 temp_r5;

    temp_r5 = target_021e389c(target_0202d690((M2C_FIELD(arg0, s32 *, 0x2B7EC) * 0xC) + (((void *)arg0) + 0x2B7A0), 0, 4), 0, 7);
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, (temp_r5 + 0xE) * 0x280, target_0200aa84(((void *)arg0) + 0xEFE8) << 7, 0x280);
    target_021fd270(arg0, 1, 2);
    target_0200d49c(((void *)arg0) + 0xEF44);
    M2C_FIELD(arg0, u8 *, 0xEF4C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xEF4C) & ~1) | 1);
}

void ov019_021f7684_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, 0x3480, target_0200aa84(((void *)arg0) + 0xF158) << 7, 0x280);
    M2C_FIELD(arg0, u8 *, 0xF0BC) = (u8) ((M2C_FIELD(arg0, u8 *, 0xF0BC) & ~1) | 1);
}

void ov019_021f76dc_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_01ff87fc(((void *)arg0) + 0x2550, 0x28, 0x3700, target_0200aa84(((void *)arg0) + 0xEFE8) << 7, 0x280);
    M2C_FIELD(arg0, u8 *, 0xEF4C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xEF4C) & ~1) | 1);
}

