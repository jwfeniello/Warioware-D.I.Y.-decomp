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


 target_020a78d0();
 target_020b48e0();
 target_020b646c();
extern M2C_UNK (*target_020c887c)();
extern void *target_021de1c0;
s32 target_020ab570();

void main_020b6460_usa_m2c(void) {
    target_020b646c();
}

void main_020b6454_usa_m2c(void) {
    target_020a78d0();
}

s32 main_020b6080_usa_m2c(void *arg0, void *arg1) {
    if ((arg0 == arg1) || (target_020ab570(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg1, s32 *, 4)) == 0)) {
        return 1;
    }
    return 0;
}

void main_020b646c_usa_m2c(void) {
    target_020c887c();
}

void main_020b649c_usa_m2c(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, void **, 0) = (void *) target_021de1c0;
    M2C_FIELD(arg2, s32 *, 4) = arg1;
    M2C_FIELD(arg2, s32 *, 8) = arg0;
    target_021de1c0 = arg2;
}

void main_020b687c_usa_m2c(void) {
    target_020b48e0();
}

void main_020b6484_usa_m2c(void) {
    M2C_FIELD(&target_020c887c, M2C_UNK (**)(), 4)();
}

