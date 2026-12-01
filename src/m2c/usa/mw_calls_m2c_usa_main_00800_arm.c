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


u16 target_02019234();

s32 main_0201d344_usa_m2c(u16 *arg0, s32 arg1) {
    u16 var_r0;

    var_r0 = *arg0;
    if (arg1 != 0) {
        var_r0 = target_02019234();
    }
    return var_r0 & 0xF;
}

u8 main_0201d360_usa_m2c(u16 *arg0, s32 arg1) {
    u16 var_r0;

    var_r0 = *arg0;
    if (arg1 != 0) {
        var_r0 = target_02019234();
    }
    return (u8) ((s32) var_r0 >> 8);
}

