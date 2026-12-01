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
 target_02009380();
 target_02009770();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f494;
extern M2C_UNK target_0220f4a4;
extern M2C_UNK target_0220f4b4;

void ov019_021f840c_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f494, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

void ov019_021f84ec_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f4b4, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xA001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 1;
}

void ov019_021f8464_usa_m2c(void) {
    target_0200136c(&target_0220f170);
    target_02009380(&target_021a0ad0, &target_0220f4a4, 0, 0);
    target_02008e20(&target_021a0b0c, 0);
    target_02009770(&target_021a0b0c, 2, 4, 0xB001, 0x1C, 0x14);
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 3;
    M2C_FIELD(&target_020c94f4, s32 *, 0x70) = 2;
}

