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


 target_020022b0();
 target_02037cf8();
 target_021f74d8();
extern u8 target_021a2b75;

void ov018_021f3438_usa_m2c(void *arg0) {
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
    if (target_021a2b75 != 0) {
        target_021a2b75 = 0;
    }
}

void ov018_021f32ec_usa_m2c(M2C_UNK arg0) {
    target_021f74d8(arg0, 0);
}

void ov018_021f331c_usa_m2c(M2C_UNK arg0) {
    target_021f74d8(arg0, 1);
}

void ov018_021f32fc_usa_m2c(M2C_UNK arg0) {
    target_021f74d8(arg0, 1);
}

void ov018_021f330c_usa_m2c(M2C_UNK arg0) {
    target_021f74d8(arg0, 0);
}

void ov018_021f3378_usa_m2c(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_r2;

    if (M2C_FIELD(arg0, s32 *, 0x209EC) == 4) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    target_02037cf8(arg0, arg1, var_r2, 0);
}

