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


 target_0204f6e8();
 target_0204f73c();
 target_0205122c();
extern M2C_UNK target_021cca7c;

void main_0204f7b8_usa_m2c(s32 *arg0) {
    s32 var_r4;

    var_r4 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0) > 0) {
        do {
            target_0204f6e8(arg0, var_r4);
            var_r4 += 1;
        } while (var_r4 < (s32) M2C_FIELD(arg0, s32 *, 0));
    }
    target_0205122c(M2C_FIELD(arg0, s32 **, 0x14));
    target_0205122c(arg0);
}

s32 main_0204f808_usa_m2c(s32 *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0))) {
        return 0;
    }
    return (M2C_FIELD(arg0, s32 *, 8) * arg1) + M2C_FIELD(arg0, s32 *, 0x14);
}

void main_0204f99c_usa_m2c(s32 *arg0, s32 arg1, s32 arg2) {
    target_0204f6e8(arg0, arg2);
    target_0204f73c(arg0, arg1, arg2);
}

s32 main_0204ffe8_usa_m2c(s32 arg0, s32 arg1) {
    s32 var_r0;

    var_r0 = arg0;
    if (var_r0 < 0) {
        M2C_FIELD(&target_021cca7c, s32 *, 4) = var_r0;
        var_r0 = arg1;
    }
    return var_r0;
}

