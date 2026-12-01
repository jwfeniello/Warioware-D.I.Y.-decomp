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


s32 target_021e8a3c();

s32 ov005_021ff718_usa_m2c(void *arg0) {
    if (target_021e8a3c(M2C_FIELD(arg0, s32 *, 0x28E7C)) == 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 0;
    }
    return 1;
}

