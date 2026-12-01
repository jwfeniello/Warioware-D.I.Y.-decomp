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


 target_02020fe4();
 target_0202178c();
 target_020219cc();
 target_02021a78();
 target_02025d0c();
 target_0202621c();
extern M2C_UNK *target_021a2b38;

void main_02025974_usa_m2c(void) {
    target_02025d0c();
}

void main_020262b0_usa_m2c(void) {
    target_0202621c(*target_021a2b38);
}

void main_020263c8_usa_m2c(s32 *arg0) {
    target_02020fe4(*arg0);
}

void main_02026418_usa_m2c(M2C_UNK **arg0) {
    target_0202178c(*arg0);
}

void main_0202647c_usa_m2c(s32 *arg0) {
    target_02021a78(*arg0);
}

s32 main_020264d8_usa_m2c(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31AC) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

s32 main_020264ac_usa_m2c(void **arg0) {
    void *temp_r0;

    temp_r0 = *arg0;
    if ((M2C_FIELD(temp_r0, u8 *, 0x31AB) != 0) && (M2C_FIELD(temp_r0, u8 *, 0x3116) == 0)) {
        return 1;
    }
    return 0;
}

void main_0202646c_usa_m2c(s32 *arg0) {
    target_020219cc(*arg0);
}

