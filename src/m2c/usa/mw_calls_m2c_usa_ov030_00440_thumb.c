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


 target_02222e35();
extern M2C_UNK target_022531a8;

void ov030_022239e8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_022531a8, s32 *, 0x10) = arg0;
}

void ov030_02223964_usa_m2c(void) {
    if (M2C_FIELD(&target_022531a8, s32 *, 0xC) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 0xC) = 0;
    }
    if (M2C_FIELD(&target_022531a8, s32 *, 4) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 4) = 0;
    }
}

s32 ov030_022239f4_usa_m2c(void) {
    return M2C_FIELD(&target_022531a8, s32 *, 0x10);
}

