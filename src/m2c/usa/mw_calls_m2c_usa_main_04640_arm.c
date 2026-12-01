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


 target_02002780();
 target_02002890();
 target_02002bf0();
 target_02003b3c();
 target_02004de0();
 target_02004f60();
 target_02005bf8();
 target_02006c98();
 target_020077e8();
 target_02007da8();
 target_0200814c();
 target_02009ae8();
 target_0200ac5c();
 target_0200c25c();
 target_020268fc();
 target_02027bb8();
 target_0202a788();
 target_02034964();
 target_020b649c();
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_02006bfc;
extern M2C_UNK target_02007808;
extern M2C_UNK target_02008034;
extern M2C_UNK target_02009e10;
extern M2C_UNK target_0200c288;
extern M2C_UNK target_020283d8;
extern M2C_UNK target_0202a7f8;
extern M2C_UNK target_020349dc;
extern M2C_UNK target_020c88a0;
extern M2C_UNK target_020c88a4;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca004;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0a0c;
extern M2C_UNK target_021a0a18;
extern M2C_UNK target_021a0a60;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ac0;
extern M2C_UNK target_021a0ac4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021a2754;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a2cc8;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a2d18;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cc984;
extern M2C_UNK target_021cc990;

void main_020b7040_usa_m2c(void) {
    target_02006c98(&target_0219f920);
}

void main_020b7000_usa_m2c(void) {
    target_02004f60(&target_020c97d8);
}

void main_020b716c_usa_m2c(void) {
    target_0202a788(&target_021a2d24);
    target_020b649c(&target_021a2d24, &target_0202a7f8, (s32) &target_021a2d18);
}

void main_020b70ac_usa_m2c(void) {
    target_0200814c(&target_021a0ac0);
}

void main_020b7014_usa_m2c(void) {
    target_02005bf8(&target_020ca010);
    target_020b649c(&target_020ca010, &target_02006bfc, (s32) &target_020ca004);
}

void main_020b70c0_usa_m2c(void) {
    target_02009ae8(&target_021a0ad0);
    target_020b649c(&target_021a0ad0, &target_02009e10, (s32) &target_021a0ac4);
}

void main_020b7140_usa_m2c(void) {
    target_02027bb8(&target_021a2cd4);
    target_020b649c(&target_021a2cd4, &target_020283d8, (s32) &target_021a2cc8);
}

void main_020b70ec_usa_m2c(void) {
    target_0200ac5c(&target_021a0b70);
}

void main_020b6fd8_usa_m2c(void) {
    target_02003b3c(&target_020c94f4);
}

void main_020b7054_usa_m2c(void) {
    target_020077e8(&target_021a0a18);
    target_020b649c(&target_021a0a18, &target_02007808, (s32) &target_021a0a0c);
}

void main_020b7080_usa_m2c(void) {
    target_02007da8(&target_021a0a6c);
    target_020b649c(&target_021a0a6c, &target_02008034, (s32) &target_021a0a60);
}

void main_020b6fac_usa_m2c(void) {
    target_02002890(&target_020c88a4);
}

void main_020b6fc0_usa_m2c(void) {
    target_02002bf0(&target_01ffe200, 0);
}

void main_020b712c_usa_m2c(void) {
    target_020268fc(&target_021a2b3c);
}

void main_020b7198_usa_m2c(void) {
    target_02034964(&target_021cc990);
    target_020b649c(&target_021cc990, &target_020349dc, (s32) &target_021cc984);
}

void main_020b6f98_usa_m2c(void) {
    target_02002780(&target_020c88a0);
}

void main_020b6fec_usa_m2c(void) {
    target_02004de0(&target_020c975c);
}

void main_020b7100_usa_m2c(void) {
    target_0200c25c(&target_021a2760);
    target_020b649c(&target_021a2760, &target_0200c288, (s32) &target_021a2754);
}

