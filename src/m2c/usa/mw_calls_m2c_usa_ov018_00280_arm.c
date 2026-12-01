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


 target_02002288();
 target_02002298();
 target_02031f8c();
 target_021f4584();
extern M2C_UNK target_021cad24;
extern s32 target_020c0b60;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2be8;
extern s32 target_021a2c20;
extern s32 target_021a2c24;
extern s32 target_021a2c40;
extern s32 target_021a2c4c;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
extern u32 target_021a2bac;
extern u32 target_021a2bfc;
extern u8 *target_021a2c1c;
extern u8 *target_021a2c50;
extern u8 target_021a2b60;
extern u8 target_021a2b6a;
extern u8 target_021a2b75;
s32 target_021f7928();

s32 ov018_021f79a0_usa_m2c(void) {
    if ((u32) M2C_FIELD(target_021a2c1c, u8 *, 6) <= 2U) {
        return 1;
    }
    return 0;
}

void ov018_021f7828_usa_m2c(void *arg0) {
    target_02002288(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 0;
    target_021a2b98 = 3;
    target_021a2c60 = 2;
    target_020c0b55 = 0;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 ov018_021f78e4_usa_m2c(void) {
    if ((target_021f7928() != 0) && (target_021a2b75 == 0)) {
        return (s32) target_021a2b60;
    }
    return (s32) *target_021a2c1c;
}

void ov018_021f773c_usa_m2c(void *arg0) {
    target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 1;
    target_021a2b98 = 5;
    target_021a2c60 = 2;
    target_020c0b55 = 1;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 ov018_021f7928_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 5) {
        return 1;
    }
    return 0;
}

u8 ov018_021f78a0_usa_m2c(void) {
    if ((target_021f7928() != 0) && (target_021a2b75 == 0)) {
        return target_021a2b6a;
    }
    return M2C_FIELD(target_021a2c1c, u8 *, 1);
}

s32 ov018_021f7a04_usa_m2c(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 3) == 0) {
        return 1;
    }
    return 0;
}

void ov018_021f77b0_usa_m2c(void *arg0) {
    target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 1;
    target_021a2b98 = 5;
    target_021a2c60 = 2;
    target_020c0b55 = 0;
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
}

s32 ov018_021f7a48_usa_m2c(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 5) == 0) {
        return 1;
    }
    return 0;
}

void ov018_021f7690_usa_m2c(void *arg0) {
    target_021f4584();
    target_02002298(M2C_FIELD(arg0, s32 *, 0x10), 0xC);
    target_02031f8c(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bfc);
    target_021a2be8 = target_021a2c20;
    target_021a2c50 = target_021a2c1c;
    target_021a2c4c = 0;
    target_021a2c40 = (s32) M2C_FIELD(target_021a2c1c, u8 *, 0);
    target_020c0b60 = (s32) M2C_FIELD(target_021a2c1c, u8 *, 1);
    target_021a2bac = target_021a2bfc;
}

s32 ov018_021f7940_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1C5CC) == 1) {
        return 1;
    }
    return 0;
}

s32 ov018_021f79c0_usa_m2c(void) {
    if (target_021a2c24 == 0) {
        return 1;
    }
    if (target_021a2c24 == 1) {
        return 0;
    }
    if (M2C_FIELD(target_021a2c1c, u8 *, 4) == 0) {
        return 1;
    }
    return 0;
}

