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


 target_0200136c();
 target_02008e20();
 target_02008fac();
 target_02009380();
 target_02009770();
 target_020169b0();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_0220f298;
extern M2C_UNK target_0220f398;
extern M2C_UNK target_0220f3b8;
extern M2C_UNK target_0220f3c8;
extern s32 target_0220f170;

void ov019_021f825c_usa_context(s32 arg0, s32 arg1) {
    target_02008fac(&target_021a0ad0, 0, arg0 + 0x2988);
    if (arg1 != 0) {
        target_020169b0(arg0 + 0x2B978, 0, 0, 0, 1U, 0, 0);
    } else {
        target_02008e20(&target_021a0b0c, 0U);
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f7b18_usa_context(s32 arg0, s32 arg1) {
    target_0200136c(&target_0220f170);
    M2C_FIELD(&target_020c94f4, s32 *, 0x188) = 5;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
    if (arg1 != 0) {
        target_02009380(&target_021a0b20, (s32) &target_0220f3b8, 0, 0);
    } else {
        target_02009380(&target_021a0b20, (s32) &target_0220f3c8, 0, 0);
    }
    target_02008e20(&target_021a0b5c, 0U);
    target_02009770(&target_021a0b5c, 4U, 7, 1U, 0x18U, 0x10U);
    target_02009770(&target_021a0b5c, 4U, 0x14, 0xD181U, 0x1AU, 3U);
}

void ov019_021f81ac_usa_context(s32 arg0, s32 arg1) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, (s32) &target_0220f298, 0, 0);
    target_02009380(&target_021a0ad0, (s32) &target_0220f398, 0x800, 0);
    if (arg1 != 0) {
        target_020169b0(arg0 + 0x2B978, 0, 0, 0, 1U, 0, 0);
    } else {
        target_02008e20(&target_021a0b0c, 0U);
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

