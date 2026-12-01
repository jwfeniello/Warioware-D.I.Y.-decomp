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


 target_0202b2ec();
 target_020387d4();
 target_021dffd4();
 target_021e13d8();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;

void ov013_021e1398_usa_m2c(void *arg0) {
    target_020387d4();
    target_021e13d8(arg0);
    target_0202b2ec(&target_021a2d24, &target_021b5d24, 1);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void ov013_021df034_usa_m2c(void) {
    target_021dffd4();
}

