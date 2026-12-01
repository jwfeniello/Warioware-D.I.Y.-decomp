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


 target_021e660c();
 target_021e67f0();
 target_021e6860();
 target_021e7a48();
 target_021fa5b0();
 target_021fc26c();
 target_021fcbf4();
 target_021fce5c();
 target_021ff748();
extern M2C_UNK target_02205eb8;
extern M2C_UNK target_02205ef0;
s32 target_02202b90();

void ov005_021e7a1c_usa_m2c(void) {
    target_021e7a48();
}

void ov005_021e79d8_usa_m2c(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    target_021ff748(arg0, 4);
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
    target_021fc26c(arg0, M2C_FIELD(&target_02205eb8, s32 *, 0), M2C_FIELD(&target_02205eb8, s32 *, 4));
}

void ov005_021e71cc_usa_m2c(void *arg0) {
    target_021fa5b0(arg0, 1);
    target_021fce5c(arg0);
    target_021fcbf4(arg0, 0, M2C_FIELD(arg0, u8 *, 0x25AA), M2C_FIELD(arg0, s32 *, 0x25D0), M2C_FIELD(arg0, s32 *, 0x25D4));
    target_021e6860(arg0);
}

void ov005_021e76d0_usa_m2c(void *arg0) {
    if (target_02202b90() == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    target_021e67f0(arg0, M2C_FIELD(&target_02205ef0, s32 *, 0), M2C_FIELD(&target_02205ef0, s32 *, 4));
}

void ov005_021e65fc_usa_m2c(void *arg0, s32 arg1) {
    target_021e660c(arg0, arg1, 2);
}

void ov005_021e7564_usa_m2c(void) {
    target_021e6860();
}

