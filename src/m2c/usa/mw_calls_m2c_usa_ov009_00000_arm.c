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


 target_020022b0();
 target_020061c8();
 target_020297b0();
 target_0202c25c();
 target_0203566c();
 target_021deb28();
 target_021df5ac();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;

void ov009_021de9bc_usa_m2c(void *arg0) {
    target_020297b0(&target_021a2d24);
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0x1E;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 1;
    target_0203566c(arg0);
    target_021deb28(arg0);
}

void ov009_021e0044_usa_m2c(void *arg0) {
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    target_020061c8(&target_020ca010);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        target_0202c25c(&target_021a2d24);
    }
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
}

void ov009_021deb10_usa_m2c(void) {
    target_021df5ac();
}

void ov009_021deb1c_usa_m2c(void) {
    target_021deb28();
}

