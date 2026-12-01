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


 target_02039814();
 target_021eb6fc();
 target_021eca68();
 target_021f4fec();
extern M2C_UNK target_021a2760;
extern s32 target_021a2c94;
s32 target_0200c3cc();

void ov017_021eb89c_usa_m2c(void) {
    target_021eb6fc();
}

void ov017_021ecac0_usa_m2c(void *arg0) {
    target_021f4fec();
    if (target_021a2c94 == 1) {
        M2C_FIELD(arg0, u8 *, 0xBE2C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xBE2C) & ~1) | 1);
        M2C_FIELD(arg0, u8 *, 0xBF9C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xBF9C) & ~1) | 1);
    }
    M2C_FIELD(arg0, u8 *, 0xE81C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xE81C) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xE98C) = (u8) ((M2C_FIELD(arg0, u8 *, 0xE98C) & ~1) | 1);
}

void ov017_021eb934_usa_m2c(void) {
    target_021eb6fc();
}

void ov017_021ecb2c_usa_m2c(void *arg0) {
    s16 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x2C62);
    switch (temp_r0) {
    case 6:
        target_02039814(arg0, target_0200c3cc(&target_021a2760, 0xF0011));
        break;
    case 7:
        target_02039814(arg0, target_0200c3cc(&target_021a2760, 0xF0012));
        break;
    default:
        target_02039814(arg0, target_0200c3cc(&target_021a2760, 0xF0010));
        break;
    }
    target_021eca68(arg0);
}

