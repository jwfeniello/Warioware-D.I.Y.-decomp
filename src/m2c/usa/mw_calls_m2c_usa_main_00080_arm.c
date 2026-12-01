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


 target_020026b8();
 target_0200274c();
 target_0209561c();
s32 target_02087ec8();

s32 main_020027f8_usa_m2c(s32 *arg0, u32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK var_r2;
    s32 temp_r0;

    if (arg2 != 0) {
        var_r2 = -0x20;
    } else {
        var_r2 = 0x20;
    }
    temp_r0 = target_02087ec8(*arg0, arg1, var_r2);
    if ((temp_r0 != 0) && (arg3 != 0)) {
        target_0209561c(temp_r0, 0, arg1);
    }
    return temp_r0;
}

void main_02002840_usa_m2c(u32 arg0) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_020026b8(arg0, var_r1, 0);
}

void main_02002884_usa_m2c(void) {
    target_0200274c();
}

void main_0200285c_usa_m2c(u32 arg0) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_020026b8(arg0, var_r1, 0);
}

void main_02002730_usa_m2c(u32 arg0, s32 arg1) {
    s32 var_r1;

    if (arg0 > 0x200U) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_020026b8(arg0, var_r1, arg1);
}

void main_02002878_usa_m2c(void) {
    target_0200274c();
}

