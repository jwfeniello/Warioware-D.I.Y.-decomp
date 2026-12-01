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


 target_02005b70();
 target_02009ec8();
 target_0200cd04();
 target_0200ea20();
 target_0203c304();

s32 main_0203d6e4_usa_m2c(s32 arg0) {
    target_02009ec8(arg0 + 0xC8);
    target_02005b70(arg0 + 0xC0);
    target_0200cd04(arg0 + 0x24);
    return arg0;
}

void main_0203cd4c_usa_m2c(s32 arg0) {
    target_0200ea20(arg0 + 0xAF10);
}

void main_0203c1a4_usa_m2c(void *arg0, void *arg1) {
    target_0203c304(arg0, M2C_FIELD(arg1, u8 *, 0xBC), 0);
}

