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
 target_020022bc();
 target_02037bd4();
 target_020387d4();
 target_021df3d4();
 target_021e0d4c();
 target_021e0e64();
 target_021e0f88();

void ov006_021e0db4_usa_m2c(void *arg0) {
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
}

void ov006_021deb2c_usa_m2c(void) {
    target_021df3d4();
}

void ov006_021df690_usa_m2c(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e0d4c(arg0, 0);
}

void ov006_021e0ab4_usa_m2c(void) {
    target_020387d4();
}

void ov006_021dff00_usa_m2c(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e0f88(arg0, (s32) M2C_FIELD(arg1, u8 *, 0xBC));
}

void ov006_021df664_usa_m2c(void *arg0, void *arg1) {
    target_02037bd4(arg0, arg1, 0, 1, 0);
    target_021e0e64(arg0, (s32) M2C_FIELD(arg1, u8 *, 0xBC));
}

void ov006_021e0dc4_usa_m2c(void *arg0) {
    target_020022bc(M2C_FIELD(arg0, s32 *, 0x10), 0);
}

