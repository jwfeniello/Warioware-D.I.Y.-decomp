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
 target_0203566c();
 target_021f76dc();
 target_021f88f8();
extern M2C_UNK target_021cad24;
extern s32 target_021a2c64;
extern s32 target_021a2c68;
s8 target_02030fec();
u32 target_0203127c();

void ov017_021f7604_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x8F50, 0, -0x20, 8, 4);
}

void ov017_021f762c_usa_m2c(s32 arg0) {
    target_0200f084(arg0 + 0x8F50, 0, 0, 8, 4);
}

void ov017_021f7424_usa_m2c(void *arg0) {
    target_0203566c();
    switch (target_021a2c68) {
    case 0:
        M2C_FIELD(arg0, s8 *, 0xFBC0) = 0;
        break;
    case 1:
        M2C_FIELD(arg0, s8 *, 0xFBC0) = target_02030fec(M2C_FIELD(&target_021cad24, void **, 0xB2C), target_021a2c64);
        break;
    }
    M2C_FIELD(arg0, u32 *, 0xFBCC) = target_0203127c(M2C_FIELD(&target_021cad24, void **, 0xB2C), target_021a2c64);
    target_021f76dc(arg0);
}

void ov017_021f75c0_usa_m2c(void) {
    target_021f88f8();
}

