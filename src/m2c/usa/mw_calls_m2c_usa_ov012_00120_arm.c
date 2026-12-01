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


 target_0202fe9c();
 target_0202fec0();
 target_0202fee4();
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c24;
extern s32 target_021c5d24;

s32 ov012_021e9fb8_usa_m2c(void) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE9) != 0) {
        return 1;
    }
    return 0;
}

void ov012_021ea0ec_usa_m2c(void) {
    target_0202fee4(&target_021b5d24, target_021c5d24);
}

void ov012_021ea0a0_usa_m2c(void) {
    target_0202fec0(&target_021b5d24, target_021c5d24);
}

void ov012_021ea080_usa_m2c(void) {
    target_0202fe9c(&target_021b5d24, target_021c5d24);
}

