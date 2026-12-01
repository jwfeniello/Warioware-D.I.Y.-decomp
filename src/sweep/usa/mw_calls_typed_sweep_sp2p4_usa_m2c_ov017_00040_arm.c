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
 target_02005bbc();
 target_0200f954();
 target_02037bd4();
 target_021f1ba0();
 target_021f1d0c();
 target_021f1dd4();
 target_021f1f6c();

void ov017_021e9994_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r3;
    s32 var_r2;

    target_02037bd4(arg0, arg1, 0U, 1, 0);
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021f1d0c(arg0);
    target_021f1ba0(arg0);
    target_0200f954(((void *)arg0) + 0x9AA8);
    M2C_FIELD(arg0, u8 *, 0x9AD4) = (u8) (M2C_FIELD(arg0, u8 *, 0x9AD4) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r3 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r3, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r3, u8 *, 0x2C) & ~1) | 1);
    target_02005bbc(((void *)arg0) + 0x2B6C, 0xA1);
}

void ov017_021e9a34_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r2;

    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_021f1dd4(arg0);
    target_0200f954(((void *)arg0) + 0x9C18);
    M2C_FIELD(arg0, u8 *, 0x9C44) = (u8) (M2C_FIELD(arg0, u8 *, 0x9C44) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r1 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r1, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r1, u8 *, 0x2C) & ~1) | 1);
}

void ov017_021e9ab0_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s32 temp_r1;
    s32 var_r2;

    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_021f1f6c(arg0);
    target_0200f954(((void *)arg0) + 0x9D88);
    M2C_FIELD(arg0, u8 *, 0x9DB4) = (u8) (M2C_FIELD(arg0, u8 *, 0x9DB4) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x1CD9C) != 0) {
        var_r2 = 3;
    } else {
        var_r2 = 1;
    }
    temp_r1 = (var_r2 * 0x170) + (s32) (((void *)arg0) + 0x8F28);
    M2C_FIELD(temp_r1, u8 *, 0x2C) = (u8) ((M2C_FIELD(temp_r1, u8 *, 0x2C) & ~1) | 1);
}

