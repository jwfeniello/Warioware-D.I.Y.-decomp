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


 target_02229764();
 target_02229dc8();
 target_02229e60();
 target_02229ef0();
 target_0222a254();
 target_0222de28();
 target_0222de38();
 target_0222e1c4();
 target_02242078();
 target_022429e0();
 target_02243524();
 target_022443c0();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_022302cc;
extern M2C_UNK target_02251180;
extern M2C_UNK target_0225120c;
extern u8 target_02255708;
s32 target_022297dc();
s32 target_022429bc();
void target_0222e98c();
void target_0222ef04();
void target_0222f3ec();
void target_0222f514();
void target_0222f85c();
void target_0222fcb8();
void target_0222ff14();
void target_022301f8();
void target_02230790();

void ov030_0222f820_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(2);
    target_0222de28(target_0222f85c);
}

void ov030_0222f3c0_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(5);
    target_0222de28(target_0222f3ec);
}

void ov030_0222fc7c_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(0);
    target_0222de28(target_0222fcb8);
}

void ov030_0222f548_usa_m2c(void) {
    target_02229e60(&target_02251180, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02230114_usa_m2c(void) {
    target_02229e60(&target_0225120c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0222ff14_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_022443c0(M2C_FIELD(&target_02255708, s32 *, 8));
    target_0222a254();
    target_02229dc8();
    target_02242078(M2C_FIELD(&target_02255708, s32 *, 4));
    target_02243524(1, 1);
    target_02243524(0, 0x14);
    if (M2C_FIELD(&target_02255708, u8 *, 1) == 0) {
        target_0222de38(0, 0);
        target_0222de28(target_0222e98c);
        return;
    }
    switch (M2C_FIELD(&target_02255708, u8 *, 0)) {
    case 0:
        target_0222de38(0, 1);
        target_0222de28(target_0222f514);
        return;
    case 1:
        target_0222de38(0, 1);
        target_0222de28(target_0222ef04);
        return;
    case 2:
        target_0222de38(0, 1);
        target_0222de28(target_02230790);
        return;
    }
}

void ov030_022301c8_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_0222e1c4(&target_022302cc);
    target_0222de28(target_022301f8);
}

void ov030_0222feb0_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255708, u8 *, 1) != 0) {
        target_02229764();
    }
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 0x14, 8);
    target_0222de28(target_0222ff14);
}

