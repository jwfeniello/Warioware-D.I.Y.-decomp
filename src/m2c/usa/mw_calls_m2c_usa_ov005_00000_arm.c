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


 target_02027bb4();
 target_021deb3c();
 target_021e3c58();
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2b3c;
extern s32 target_020c0b78;
void * target_0200c3cc();

void ov005_021debb4_usa_m2c(s8 *arg0) {
    void *temp_r0;

    temp_r0 = target_0200c3cc(&target_021a2760, 0x700AF);
    M2C_FIELD(arg0, s8 *, 0) = M2C_FIELD(temp_r0, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 1) = (s8) M2C_FIELD(temp_r0, s8 *, 1);
    M2C_FIELD(arg0, s8 *, 2) = (s8) M2C_FIELD(temp_r0, s8 *, 2);
}

void ov005_021e0ff8_usa_m2c(void) {
    target_021e3c58();
}

void ov005_021e0b80_usa_m2c(void) {
    if (target_020c0b78 == 3) {
        return;
    }
    target_021deb3c();
    target_02027bb4();
    M2C_FIELD(&target_021a2b3c, u8 *, 5) = (u8) (M2C_FIELD(&target_021a2b3c, u8 *, 5) | 0x80);
}

s32 ov005_021e09b8_usa_m2c(void) {
    if (target_020c0b78 != 3) {
        return 1;
    }
    return 0;
}

s32 ov005_021e09d4_usa_m2c(void) {
    if (target_020c0b78 != 2) {
        return 1;
    }
    return 0;
}

