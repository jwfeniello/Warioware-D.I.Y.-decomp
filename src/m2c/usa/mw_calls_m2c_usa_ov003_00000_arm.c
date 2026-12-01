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


 target_02002298();
 target_020022b0();
 target_021de7e4();
 target_021def6c();
extern s32 target_021a2c24;
extern s32 target_021a2cbc;

void ov003_021de7cc_usa_m2c(void) {
    target_021def6c();
}

void ov003_021de7d8_usa_m2c(void) {
    target_021de7e4();
}

void ov003_021df3b0_usa_m2c(void *arg0) {
    target_020022b0(M2C_FIELD(arg0, s32 *, 0x10));
}

void ov003_021df2cc_usa_m2c(void *arg0) {
    switch (target_021a2cbc) {
    case 0:
        target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 3);
        target_021a2c24 = 0;
        return;
    case 1:
        target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 0x1F);
        return;
    case 2:
        target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 0x1E);
        return;
    }
}

