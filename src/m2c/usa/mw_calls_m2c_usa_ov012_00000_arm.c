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
 target_021e18f4();
 target_021e61e0();

void ov012_021dfd40_usa_m2c(void) {
    target_021e18f4();
}

void ov012_021e0028_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x8FC4, 0, 0, 8, 4);
}

void ov012_021e0000_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x8FC4, 0, -0x20, 8, 4);
}

void ov012_021e1abc_usa_m2c(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e61e0(arg0);
}

