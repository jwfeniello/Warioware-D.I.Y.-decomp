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


 target_0200f084();
 target_02037bd4();
 target_021dfc24();
 target_021e0084();

void ov014_021dfdac_usa_m2c(void *arg0, M2C_UNK arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e0084(arg0, arg1);
}

void ov014_021dee10_usa_m2c(void) {
    target_021dfc24();
}

void ov014_021def28_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x5F54, 0, 0, 8, 4);
}

void ov014_021def00_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x5F54, 0, -0x20, 8, 4);
}

