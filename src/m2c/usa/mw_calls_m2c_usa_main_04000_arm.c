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


 target_02093e0c();
 target_02096328();
 target_0209633c();
 target_02097064();

void main_02096fe8_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    target_02096328();
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x3C) = arg2;
    target_02093e0c(arg0 + 0x3C + (arg1 * 4), 4);
    target_0209633c();
}

void main_02097058_usa_m2c(void) {
    target_02097064();
}

