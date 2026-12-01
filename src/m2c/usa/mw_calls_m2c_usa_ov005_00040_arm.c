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
 target_0201db08();
 target_0202c25c();
 target_021e3f78();
 target_021e4b50();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
extern void *target_021a2b34;

void ov005_021e3f34_usa_m2c(void *arg0) {
    target_0201db08(target_021a2b34);
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) == 0) {
        return;
    }
    target_0202c25c(&target_021a2d24);
}

void ov005_021e49dc_usa_m2c(void *arg0, void *arg1) {
    target_021e4b50(arg0, arg1, 2, 0x7001C);
}

void ov005_021e49c4_usa_m2c(void *arg0, void *arg1) {
    target_021e4b50(arg0, arg1, 1, 0x7001B);
}

void ov005_021e413c_usa_m2c(void *arg0) {
    target_021e3f78(arg0, 0);
}

void ov005_021e49ac_usa_m2c(void *arg0, void *arg1) {
    target_021e4b50(arg0, arg1, 0, 0x7001D);
}

