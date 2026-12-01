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


 target_021ee064();
 target_021ee190();
 target_02202d18();
extern s32 target_020c0b78;
extern s32 target_021a2b80;

void ov005_021ed584_usa_m2c(void) {
    target_021ee190();
}

void ov005_021ed590_usa_m2c(void *arg0, s32 arg1) {
    target_021ee064(arg0, arg1, 0);
}

void ov005_021eec68_usa_m2c(M2C_UNK arg0) {
    target_020c0b78 = 0;
    target_02202d18(arg0, target_021a2b80);
}

void ov005_021ed5b0_usa_m2c(void *arg0, s32 arg1) {
    target_021ee064(arg0, arg1, 2);
}

void ov005_021ed5a0_usa_m2c(void *arg0, s32 arg1) {
    target_021ee064(arg0, arg1, 1);
}

