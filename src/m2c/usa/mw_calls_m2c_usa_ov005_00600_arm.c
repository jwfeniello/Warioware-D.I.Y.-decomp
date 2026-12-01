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


 target_021fb0bc();
 target_021fb390();

void ov005_021fb6bc_usa_m2c(void *arg0) {
    target_021fb390(arg0, 0);
}

void ov005_021fb6ac_usa_m2c(void *arg0) {
    target_021fb390(arg0, 1);
}

void ov005_021fb384_usa_m2c(void) {
    target_021fb0bc();
}

s32 ov005_021fbc44_usa_m2c(void *arg0) {
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28D18);
    var_r0 = 1;
    if (temp_r1 == 2) {
        return 1;
    }
    if ((u32) (temp_r1 - 4) > 3U) {
        var_r0 = 0;
    }
    return var_r0;
}

s32 ov005_021fc1d8_usa_m2c(void *arg0) {
    s32 var_r0;

    var_r0 = 1;
    M2C_FIELD(arg0, s8 *, 0x254D) = 1;
    if (M2C_FIELD(arg0, s32 *, 0x2544) != 0) {
        var_r0 = 0;
    }
    return var_r0;
}

