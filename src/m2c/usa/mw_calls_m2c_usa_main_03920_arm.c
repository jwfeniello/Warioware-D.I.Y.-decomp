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


 target_02094ec0();
 target_0209623c();
 target_02096264();
 target_020962ac();

void main_02095f44_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_0209623c(arg0, 6, arg1, 2);
}

void main_02095f90_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    target_02096264(arg0, arg1, 9, arg2, 1);
}

void main_020953b4_usa_m2c(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    s32 var_r1;
    u32 temp_ip;
    u32 temp_r0;

    var_r1 = arg1;
    if (arg0 != 0) {
        return;
    }
    temp_ip = var_r1 & 0xFF000000;
    switch (arg3) {
    case 0x800000:
        var_r1 -= arg2;
        break;
    case 0x0:
        var_r1 += arg2;
        break;
    }
    temp_r0 = var_r1 & 0xFF000000;
    if ((temp_ip != 0x04000000) && (temp_ip < 0x08000000U) && (temp_r0 != 0x04000000) && (temp_r0 < 0x08000000U)) {
        return;
    }
    target_02094ec0();
}

void main_02095f5c_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_0209623c(arg0, 4, arg1, 1);
}

void main_02095f74_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    target_02096264(arg0, arg1, 0xC, arg2, 2);
}

void main_02095f2c_usa_m2c(M2C_UNK arg0, M2C_UNK arg1) {
    target_0209623c(arg0, 0x1A, arg1, 2);
}

void main_02095eec_usa_m2c(M2C_UNK arg0) {
    target_020962ac(3, arg0, 0, 0, 0);
}

void main_02095ea4_usa_m2c(M2C_UNK arg0) {
    target_020962ac(1, arg0, 0, 0, 0);
}

void main_02095ec4_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    target_020962ac(2, arg0, arg1, arg2, arg3);
}

void main_02095fac_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, s32 arg2) {
    target_020962ac(9, arg0, arg1, arg2, 0);
}

