/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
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


 target_02229564();
 target_02229cf4();
 target_02229e60();
 target_02229ef0();
 target_02229f28();
 target_0222a320();
 target_0222a4a4();
 target_0222de28();
 target_0222de38();
 target_0222e14c();
 target_0222e1c4();
 target_022307d8();
 target_0223ce28();
 target_0223d1e0();
 target_0223d248();
 target_0224312c();
 target_02243524();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_02251220;
extern s8 target_02255718;
extern u8 target_02255714;
s32 target_0222e1a8();
s32 target_022429bc();
void target_02230210();
void target_02230354();
void target_0223043c();
void target_0223065c();
void target_02230858();
void target_022308d8();
void target_02230adc();
void target_02230cc4();

void ov030_02230410_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(5);
    target_0222de28(target_0223043c);
}

void ov030_02230238_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_0222e1a8() == 0) {
        return;
    }
    target_0222a4a4();
    target_02229564();
    target_0224312c(0);
    target_02243524(0, 0x15);
    target_0222de38(0, 1);
    if (target_02255714 == 0) {
        target_0222de28(target_02230cc4);
        return;
    }
    if (target_02255714 == 2) {
        target_0222de28(target_02230adc);
        return;
    }
    target_0222de28(target_02230354);
}

void ov030_02230620_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(4);
    target_0222de28(target_0223065c);
}

void ov030_02230790_usa_m2c(void) {
    target_02255718 = 0;
    target_022307d8();
    target_0222a320(0x13);
    target_02229cf4(0x3C, -1, 0);
    target_02229f28(0x1B);
    target_0222de28(target_02230858);
}

void ov030_022307d8_usa_m2c(void) {
    target_02229e60(&target_02251220, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_022308ac_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(3);
    target_0222de28(target_022308d8);
}

void ov030_022302cc_usa_m2c(s32 arg0) {
    if (arg0 == 2) {
        target_0223ce28();
        target_02255714 = 1;
        target_0223d248();
        target_0223d1e0(0x10);
    } else if (arg0 == 3) {
        target_02255714 = 2;
        target_0223d248();
        target_0223d1e0(0x12);
    } else {
        target_02255714 = 0;
        target_0223d248();
        target_0223d1e0(0x12);
    }
    target_0222e1c4(0);
    target_0222e14c();
    target_0222de28(target_02230210);
}

