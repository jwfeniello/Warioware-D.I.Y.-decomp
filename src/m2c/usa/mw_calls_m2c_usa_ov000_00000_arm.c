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


 target_02002298();
 target_021e0f54();
 target_021e1244();

void ov000_021e1208_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r2;

    var_r2 = arg2;
    if (var_r2 > 0) {
        var_r2 = 0;
    }
    if (var_r2 < -0x10) {
        var_r2 = -0x10;
    }
    target_021e1244(arg0, arg1, var_r2);
}

void ov000_021e0854_usa_m2c(void) {
    target_021e0f54();
}

void ov000_021e1044_usa_m2c(void *arg0) {
    target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 2);
}

void ov000_021e1228_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r2;

    var_r2 = arg2;
    if (var_r2 > 0x10) {
        var_r2 = 0x10;
    }
    if (var_r2 < 0) {
        var_r2 = 0;
    }
    target_021e1244(arg0, arg1, var_r2);
}

