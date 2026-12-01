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


 target_0222b92c();
 target_0222d298();
extern void *target_022556bc;
extern void *target_022556c0;

void ov030_0222ce50_usa_m2c(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556c0, s8 *, 0x62)) {
        return;
    }
    target_0222d298(arg0, 1);
    target_0222d298(M2C_FIELD(target_022556c0, s8 *, 0x62), 0);
    M2C_FIELD(target_022556c0, s8 *, 0x62) = arg0;
}

void ov030_0222b3a8_usa_m2c(s8 arg0) {
    if (arg0 == M2C_FIELD(target_022556bc, s8 *, 0x11F)) {
        return;
    }
    target_0222b92c(arg0, 1);
    target_0222b92c(M2C_FIELD(target_022556bc, s8 *, 0x11F), 0);
    M2C_FIELD(target_022556bc, s8 *, 0x11F) = arg0;
}

