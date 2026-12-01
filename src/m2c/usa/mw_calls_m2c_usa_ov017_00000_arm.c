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


 target_0200f084();
 target_02011960();
 target_02035ad4();
 target_02037bd4();
extern u32 target_021a2c94;

void ov017_021e46b0_usa_m2c(void) {
    target_02035ad4();
}

void ov017_021e4664_usa_m2c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void ov017_021e7c58_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
}

void ov017_021e48ac_usa_m2c(s32 arg0) {
    target_02011960(arg0 + 0x8F28, 0, 0);
}

void ov017_021e46d4_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0xE5A8, 0, -0x20, 8, 4);
}

void ov017_021e46fc_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0xE5A8, 0, 0, 8, 4);
}

s32 ov017_021e3080_usa_m2c(void) {
    if ((u32) (target_021a2c94 - 3) <= 2U) {
        return 1;
    }
    return 0;
}

void ov017_021e4680_usa_m2c(s8 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = (s8) arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = (s8) arg2;
    }
}

