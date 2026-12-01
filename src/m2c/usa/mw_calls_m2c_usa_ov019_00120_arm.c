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


 target_021f1790();
 target_021f9654();
 target_022011e0();

void ov019_021effb0_usa_m2c(void *arg0, void *arg1) {
    target_021f1790(arg0, M2C_FIELD(arg0, s32 *, 0x2B814), M2C_FIELD(arg0, u32 *, 0x2B818));
    M2C_FIELD(arg1, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg1, u8 *, 0x2C) & ~1) | 1);
    target_021f9654(arg0);
}

void ov019_021eff6c_usa_m2c(void *arg0) {
    target_021f1790(arg0, M2C_FIELD(arg0, s32 *, 0x2B814), M2C_FIELD(arg0, u32 *, 0xEBCC));
    M2C_FIELD(arg0, u8 *, 0xDB44) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDB44) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0xDCB4) = (u8) ((M2C_FIELD(arg0, u8 *, 0xDCB4) & ~1) | 1);
}

void ov019_021f0550_usa_m2c(void *arg0) {
    M2C_UNK var_r1;

    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1F448) << 0x1C) >> 0x1F) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    target_022011e0(arg0, var_r1);
}

