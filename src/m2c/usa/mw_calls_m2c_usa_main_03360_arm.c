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


 target_020877dc();
 target_02087974();
 target_0209986c();
 target_020998ac();
 target_02099974();
extern s32 target_02087558();
extern s32 target_020878d0();

s32 main_020875d8_usa_m2c(void) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = (u32) target_02087558();
    var_r1 = 0;
    if (temp_r0 >= 0x1CU) {
        var_r1 = 3;
    } else if (temp_r0 >= 0x16U) {
        var_r1 = 2;
    } else if (temp_r0 >= 0x10U) {
        var_r1 = 1;
    }
    return var_r1;
}

void main_02087684_usa_m2c(void) {
    target_02099974();
}

void main_02087974_usa_m2c(s32 arg0) {
    target_020877dc(target_020878d0(), arg0);
}

void main_020880d0_usa_m2c(void) {
    target_02087974();
}

void main_02087ebc_usa_m2c(void) {
    target_02087974();
}

void main_0208766c_usa_m2c(void) {
    target_0209986c();
}

void main_02087678_usa_m2c(void) {
    target_020998ac();
}

