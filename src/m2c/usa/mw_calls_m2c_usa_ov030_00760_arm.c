/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
#define InitSetupWindow target_0223e494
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
 target_02229cf4();
 target_02229dc8();
 target_02229e60();
 target_02229ef0();
 target_02229f28();
 target_0222a090();
 target_0222a254();
 target_0222a30c();
 target_0222a320();
 target_0222de28();
 target_0222de38();
 target_0222def4();
 target_0222df84();
 target_0222dff0();
 target_0222eec4();
 target_0222ef4c();
 target_0223c5c4();
 target_0223d1e0();
 InitSetupWindow();
 target_02242078();
 target_022426f0();
 target_022429e0();
 target_02243524();
 target_022438b4();
 target_0224391c();
 target_02244c98();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_02251158;
extern M2C_UNK target_0225116c;
extern s32 target_022556f8;
extern u8 target_022556fc;
extern u8 target_02255704;
s32 target_02229794();
s32 target_0222dec0();
s32 target_022429bc();
void target_0222e64c();
void target_0222e98c();
void target_0222eb84();
void target_0222ed40();
void target_0222efcc();
void target_0222f05c();
void target_0222f13c();
void target_0222f1c0();
void target_0222f278();
void target_0222f9c4();
void target_02238e70();

void ov030_0222e640_usa_m2c(void) {
    target_0224391c();
}

void ov030_0222ecf0_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_02229794();
    switch (temp_r0) {
    case 0:
        target_0223d1e0(7);
        target_0222de28(target_0222e64c);
        return;
    case 1:
        target_0223d1e0(6);
        target_0222eec4();
        target_0222de28(target_0222ed40);
        return;
    }
}

void ov030_0222edac_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_0222a254();
    target_02229dc8();
    target_02242078(M2C_FIELD(&target_022556fc, s32 *, 4));
    target_02243524(1, 1);
    target_02243524(0, 0x14);
    switch (M2C_FIELD(&target_022556fc, u8 *, 0)) {
    case 0:
        target_0222de38(1, 0);
        target_0222de28(target_02238e70);
        return;
    case 1:
        target_0222de38(0, 0);
        target_0222de28(target_0222f9c4);
        return;
    }
}

void ov030_0222f30c_usa_m2c(void) {
    target_02229e60(&target_0225116c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0222e630_usa_m2c(M2C_UNK arg0) {
    target_022438b4(arg0, 0x20);
}

void ov030_0222e688_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02244c98(0, 0);
    target_02244c98(1, 0);
    target_022426f0(1);
    target_022426f0(0);
    target_0222a30c();
    target_0222a090();
    target_0222dff0(target_022556f8);
    target_0222df84();
    target_0223c5c4();
    target_0222def4();
}

void ov030_0222eb48_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(0);
    target_0222de28(target_0222eb84);
}

void ov030_0222f0d4_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_02229794();
    switch (temp_r0) {
    case 0:
        target_0223d1e0(7);
        target_0222de28(target_0222f13c);
        return;
    case 1:
        target_0223d1e0(6);
        InitSetupWindow(0x18, 0, 1, -1, 0);
        target_02229820();
        target_0222de28(target_0222f278);
        return;
    }
}

void ov030_0222e918_usa_m2c(void) {
    s32 temp_r0;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    temp_r0 = target_0222dec0();
    switch (temp_r0) {
    case 0:
        target_0222de38(0, 1);
        target_0222de28(target_0222e98c);
        return;
    case 1:
        target_0222de38(1, 1);
        target_0222de28(target_02238e70);
        return;
    }
}

void ov030_0222ef4c_usa_m2c(void) {
    target_02229e60(&target_02251158, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0222f020_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(3);
    target_0222de28(target_0222f05c);
}

void ov030_0222ef04_usa_m2c(void) {
    target_02255704 = 0;
    target_0222ef4c();
    target_0222a320(0x12);
    target_02229cf4(0x3B, -1, 0);
    target_02229f28(0x17);
    target_0222de28(target_0222efcc);
}

void ov030_0222f15c_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if (target_02255704 == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_0222f1c0);
}

