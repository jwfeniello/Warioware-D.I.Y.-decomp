/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
#define LoadBgCharDataE target_02091e44
/* NAMES END */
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


 target_02229764();
 target_02229820();
 target_02229e60();
 target_02229ef0();
 target_0222de28();
 target_0223d1e0();
 target_022429e0();
extern M2C_UNK target_0209182c;
extern M2C_UNK target_020918d8;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK target_022512f4;
extern M2C_UNK target_02251308;
extern M2C_UNK target_02251320;
extern M2C_UNK target_02251338;
extern u8 target_02255738;
s32 target_0208f824();
s32 target_022429bc();
s32 target_02244b80();
void target_02232484();
void target_02232b20();
void target_02233084();
void target_02233140();

void ov030_02232448_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(0);
    target_0222de28(target_02232484);
}

void ov030_022331d8_usa_m2c(void) {
    s32 temp_r1;

    if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x56) == 0) {
        return;
    }
    temp_r1 = 0x01FF0000 & ((target_0208f824(M2C_FIELD(&target_02255738, u16 *, 2), 0x1C) - 0x32) << 0x10);
    M2C_FIELD((void *)0x04000010, s32 *, 0) = temp_r1;
    M2C_FIELD((void *)0x04000010, s32 *, 8) = temp_r1;
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x56) = 0U;
}

void ov030_02233440_usa_m2c(void) {
    if ((M2C_FIELD(&target_02255738, u16 *, 2) == M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u16 *, 0x40)) || ((u32) M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x51) <= 4U)) {
        if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) != 0) {
            return;
        }
        target_0223d1e0(9);
        M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) = 1U;
        return;
    }
    target_0223d1e0(0x13);
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0x38) = target_02244b80(0, target_02233140, 0, 0x78);
}

void ov030_022333cc_usa_m2c(void) {
    if (M2C_FIELD(&target_02255738, u16 *, 2) == 0) {
        if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) != 0) {
            return;
        }
        target_0223d1e0(9);
        M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x59) = 1U;
        return;
    }
    target_0223d1e0(0x13);
    M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), s32 *, 0x38) = target_02244b80(0, target_02233084, 0, 0x78);
}

void ov030_02232ab0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(M2C_FIELD(&target_02255738, void **, 4), u8 *, 0x54) != 0) {
        target_02229764();
    } else {
        target_02229820();
    }
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 0x1D, 8);
    target_0222de28(target_02232b20);
}

void ov030_0223367c_usa_m2c(void) {
    target_02229e60(&target_022512f4, &target_020918d8);
    target_02229e60(&target_02251308, &LoadBgCharDataE);
    target_02229e60(&target_02251320, &target_0209182c);
    target_02229e60(&target_02251338, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 2;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

