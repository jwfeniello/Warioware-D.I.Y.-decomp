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


extern s32 *target_02252874;

void ov030_02217b48_usa_m2c(s32 arg0) {
    M2C_FIELD(target_02252874, s32 *, 0x28) = (s32) M2C_FIELD(target_02252874, s32 *, 0x24);
    M2C_FIELD(target_02252874, s32 *, 0x24) = arg0;
}

