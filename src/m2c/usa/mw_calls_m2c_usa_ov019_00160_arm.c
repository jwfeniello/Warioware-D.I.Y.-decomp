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
 target_0200906c();
 target_02009380();
 target_02009770();
 target_020169b0();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f388;
extern M2C_UNK target_0220f398;
extern M2C_UNK target_0220f3a8;
extern M2C_UNK target_0220f3d8;
extern M2C_UNK target_0220f3e8;
extern M2C_UNK target_0220f3f8;
extern M2C_UNK target_0220f404;
extern M2C_UNK target_0220f414;
extern M2C_UNK target_0220f454;
extern M2C_UNK target_0220f464;
extern M2C_UNK target_0220f474;
extern M2C_UNK target_0220f484;

void ov019_021f7bf8_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0b20, &target_0220f3d8, 0, 0);
    target_02008e20(&target_021a0b5c, 0);
    target_02009770(&target_021a0b5c, 2, 6, 0xA001, 0x1C, 0x12);
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = 0;
}

void ov019_021f7f14_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f414, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 1;
}

void ov019_021f7abc_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
    target_02009380(&target_021a0b20, &target_0220f3a8, 0, 0);
    target_02008e20(&target_021a0b5c, 0);
}

void ov019_021f7a04_usa_m2c(s32 arg0) {
    target_0200136c(&target_0220f170);
    M2C_FIELD(&target_020c94f4, s32 *, 0x188) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = -0x18;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
    target_02009380(&target_021a0b20, &target_0220f388, 0, 0);
    target_02009380(&target_021a0b20, &target_0220f398, 0x800, 0);
    target_0200906c(&target_021a0b5c, 4, 4, 0x18, 0x10, arg0 + 0x2910, 0, 0);
}

void ov019_021f82e4_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02008e20(&target_021a0ad0, 0);
    target_02009380(&target_021a0ad0, &target_0220f474, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x11);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f8378_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02008e20(&target_021a0ad0, 0);
    target_02009380(&target_021a0ad0, &target_0220f484, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x11);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f80b0_usa_m2c(s32 arg0) {
    target_02008fac(&target_021a0ad0, 0, arg0 + 0x2938);
    target_02008e20(&target_021a0b0c, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f7e8c_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f404, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 1;
}

void ov019_021f80f8_usa_m2c(void *arg0) {
    target_0200136c(&target_0220f170);
    if (M2C_FIELD(arg0, s32 *, 0x2B7F8) != 0) {
        target_02009380(&target_021a0ad0, &target_0220f454, 0, 0);
    } else {
        target_02009380(&target_021a0ad0, &target_0220f464, 0, 0);
    }
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f7950_usa_m2c(s32 arg0, s32 arg1) {
    target_0200136c(&target_0220f170);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = -0x18;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x198) = 3;
    target_02009380(&target_021a0b20, &target_0220f388, 0, 0);
    target_02009380(&target_021a0b20, &target_0220f398, 0x800, 0);
    target_02008e20(&target_021a0b5c, 0);
    target_020169b0(arg0 + 0x2B984, 0, 0, arg1, 1, 0, 0);
}

void ov019_021f7d38_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f3f8, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 1;
}

void ov019_021f7c94_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f3e8, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 0, 0xA001, 0x1C, 0x15);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0x10;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = -0xC0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = -0xC0;
}

