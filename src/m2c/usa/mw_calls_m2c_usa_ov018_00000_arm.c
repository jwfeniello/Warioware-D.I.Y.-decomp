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


 target_0200f084();
 target_02011960();
 target_0203566c();
 target_021e2770();
 target_021e47a4();
extern s32 target_021a2be4;
extern s32 target_021a2c48;
extern u8 target_020c0b57;

void ov018_021de4e0_usa_m2c(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void ov018_021e2604_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x529C, 0, 0, 8, 4);
}

void ov018_021e145c_usa_m2c(void *arg0) {
    target_0203566c();
    target_021a2c48 = 0;
    target_021a2be4 = -1;
    target_020c0b57 = 1;
    target_021e2770(arg0);
}

void ov018_021e24d8_usa_m2c(void) {
    target_021e47a4();
}

void ov018_021e2754_usa_m2c(s32 arg0) {
    target_02011960(arg0 + 0x314C, 0, 0);
}

void ov018_021e25dc_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x529C, 0, -0x20, 8, 4);
}

