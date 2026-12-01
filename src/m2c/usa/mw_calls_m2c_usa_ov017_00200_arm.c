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


 target_02005be0();
 target_0200ea20();
 target_0200f084();
 target_02011960();
 target_02031458();
 target_020b3f68();
 target_021e4664();
 target_021e8968();
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
extern s32 target_021f5c98();
extern s32 target_021f5cb8();
extern u32 target_021a2c88;

void ov017_021f51e0_usa_m2c(s32 arg0) {
    target_021e8968(arg0, arg0 + 0xB318);
}

void ov017_021f51c8_usa_m2c(s32 arg0) {
    target_02005be0(arg0 + 0x2B6C, 0);
}

s32 ov017_021f5d20_usa_m2c(void *arg0) {
    s32 sp0;
    s32 temp_r1_2;
    s32 temp_r2;
    u32 temp_r1;

    sp0 = (s32) target_021f5cb8();
    temp_r2 = M2C_FIELD(arg0, s32 *, 0x1DD58);
    temp_r1 = temp_r2 - M2C_FIELD(arg0, s32 *, 0x1DD60);
    temp_r1_2 = temp_r1 + (temp_r1 >> 0x1F);
    target_021e4664(&sp0, temp_r1_2 >> 1, (temp_r2 - (temp_r1_2 >> 1)) - 1);
    return sp0;
}

void ov017_021f5c98_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1DD84);
    target_020b3f68((M2C_FIELD(arg0, s32 *, 0x1DD64) * temp_r3) + arg1, temp_r3);
}

void ov017_021f3720_usa_m2c(s32 arg0) {
    M2C_UNK var_r1;
    M2C_UNK var_r1_2;
    s32 temp_r4;

    temp_r4 = target_02031458(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c);
    target_02011960(arg0 + 0xC0E0, 0U, target_021a2c88);
    target_02011960(arg0 + 0xC3C0, 0U, temp_r4 - 1);
    target_0200f084(arg0 + 0xC250, (s16) ((target_021a2c88 * 0xC) + 0xB2), 0x43, 8, 4);
    if (temp_r4 >= 2) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_0200ea20(arg0 + 0xCF40, var_r1);
    if (temp_r4 >= 2) {
        var_r1_2 = 1;
    } else {
        var_r1_2 = 0;
    }
    target_0200ea20(arg0 + 0xD0B0, var_r1_2);
}

s32 ov017_021f5cd8_usa_m2c(void *arg0) {
    s32 sp0;
    s32 temp_r1_2;
    s32 temp_r2;
    u32 temp_r1;

    sp0 = (s32) target_021f5c98();
    temp_r2 = M2C_FIELD(arg0, s32 *, 0x1DD54);
    temp_r1 = temp_r2 - M2C_FIELD(arg0, s32 *, 0x1DD5C);
    temp_r1_2 = temp_r1 + (temp_r1 >> 0x1F);
    target_021e4664(&sp0, temp_r1_2 >> 1, (temp_r2 - (temp_r1_2 >> 1)) - 1);
    return sp0;
}

void ov017_021f5cb8_usa_m2c(void *arg0, s32 arg1) {
    s32 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s32 *, 0x1DD84);
    target_020b3f68((M2C_FIELD(arg0, s32 *, 0x1DD68) * temp_r3) + arg1, temp_r3);
}

