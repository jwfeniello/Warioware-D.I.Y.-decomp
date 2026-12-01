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


 target_021de888();
 target_021ee34c();
 target_021ee398();
 target_021efa98();
 target_021f9f98();
extern void *target_021a2b90;

void ov005_021ef5bc_usa_m2c(M2C_UNK arg0) {
    target_021f9f98(arg0, 0);
}

s32 ov005_021efa54_usa_m2c(void) {
    if (M2C_FIELD(target_021a2b90, u8 *, 0x1041) != 0) {
        return 1;
    }
    if ((M2C_FIELD(target_021a2b90, s32 *, 0x15C8) == 0) && (M2C_FIELD(target_021a2b90, s32 *, 0x1680) == 0) && (M2C_FIELD(target_021a2b90, s32 *, 0x1738) == 0)) {
        return 1;
    }
    return 0;
}

void ov005_021eef8c_usa_m2c(void) {
    target_021ee398();
}

void ov005_021ef5cc_usa_m2c(M2C_UNK arg0) {
    target_021f9f98(arg0, 0);
}

void ov005_021efae8_usa_m2c(s32 arg0, void *arg1) {
    s32 sp8;
    s32 sp4;
    s32 sp0;

    sp8 = 0;
    sp4 = 0;
    sp0 = 0;
    target_021de888(&sp8, &sp4, &sp0, arg1);
    target_021efa98(arg0, sp8, sp4, sp0);
}

void ov005_021eef80_usa_m2c(void) {
    target_021ee34c();
}

