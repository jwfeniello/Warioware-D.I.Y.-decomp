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


 target_02037bd4();
 target_02037cf8();
 target_021f131c();
 target_021f1474();
 target_021f1d0c();

void ov017_021e98f4_usa_m2c(void *arg0, s32 arg1) {
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_02037cf8(arg0, (void *) arg1, 0U, 0);
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021f1d0c(arg0);
    target_021f1474(arg0);
}

void ov017_021e9944_usa_m2c(void *arg0, s32 arg1) {
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    target_02037cf8(arg0, (void *) arg1, 0U, 0);
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021f1d0c(arg0);
    target_021f131c(arg0);
}

