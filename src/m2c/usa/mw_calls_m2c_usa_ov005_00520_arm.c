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


 target_0208a224();
 target_021f7120();
 target_021f81e4();
 target_02202d18();
extern s32 target_020c0b78;

void ov005_021f81d8_usa_m2c(void) {
    target_021f81e4();
}

void ov005_021f72a4_usa_m2c(void) {
    target_021f7120();
}

void ov005_021f6708_usa_m2c(M2C_UNK arg0) {
    target_020c0b78 = 1;
    target_02202d18(arg0, 0);
}

void ov005_021f7e90_usa_m2c(s32 *arg0, void *arg1, s32 arg2) {
    target_0208a224(arg0, M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 8), M2C_FIELD(arg1, s32 *, 0xC), arg2);
}

