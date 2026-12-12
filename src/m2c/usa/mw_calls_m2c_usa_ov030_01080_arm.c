/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSetupWindow target_0223e494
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


 target_02229494();
 target_02229564();
 target_02229764();
 target_02229820();
 target_02229dc8();
 target_02229e60();
 target_02229ef0();
 target_02229f28();
 target_0222a37c();
 target_0222de28();
 target_0222de38();
 target_0222e50c();
 target_0222e5ec();
 target_02237ae4();
 target_02237efc();
 target_0223832c();
 target_0223d1e0();
 target_0223d248();
 InitSetupWindow();
 target_022429e0();
 target_0224312c();
 target_02243524();
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK target_022514b8;
extern M2C_UNK target_022514cc;
extern s8 target_02255760;
extern u8 target_02255758;
extern u8 target_0225575c;
s32 target_022297dc();
s32 target_0222e530();
s32 target_022429bc();
void target_022379c0();
void target_02237b64();
void target_02237bc4();
void target_02237c74();
void target_02237d08();
void target_02237e54();
void target_02237ec0();
void target_02237f7c();
void target_02237fdc();
void target_0223808c();
void target_02238110();
void target_022382a4();
void target_022382f0();
void target_022383ac();
void target_02239bb0();

s32 ov030_02237ea0_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_02237ae4_usa_m2c(void) {
    target_02229e60(&target_022514b8, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02237dd0_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_0222e530();
    switch (temp_r0) {
    case 2:
        target_02255758 = 1;
        target_0222de28(target_02237c74);
        return;
    case 4:
        target_02255758 = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        target_02229820();
        target_0222de28(target_02237e54);
        return;
    }
}

void ov030_02237fb0_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(1);
    target_0222de28(target_02237fdc);
}

void ov030_02237aa8_usa_m2c(void) {
    target_02255758 = 0;
    target_02237ae4();
    target_0222a37c();
    target_02229f28(0x25);
    target_02229494(1);
    target_0222de28(target_02237b64);
}

void ov030_02237c94_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_02255758 == 0) {
        target_02229764();
    }
    if (target_02255758 == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_02237d08);
}

void ov030_02237ec0_usa_m2c(void) {
    target_0225575c = 0;
    target_02237efc();
    target_0222a37c();
    target_02229f28(0x2A);
    target_02229494(2);
    target_0222de28(target_02237f7c);
}

void ov030_022380ac_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if (target_0225575c == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_02238110);
}

void ov030_02237970_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    InitSetupWindow(0x44, 5, 1, -1, 0);
    target_0222de28(target_022379c0);
}

void ov030_022381cc_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_0222e530();
    switch (temp_r0) {
    case 3:
        target_0225575c = 1;
        target_0223d248();
        target_0222e5ec();
        target_0222de28(target_0223808c);
        return;
    case 4:
        target_0225575c = 0;
        target_0223d248();
        target_0223d1e0(9);
        InitSetupWindow(0xD, 1, 1, -1, 0);
        target_02229820();
        target_0222de28(target_022382a4);
        return;
    case 5:
        target_0225575c = 0;
        target_0223d248();
        target_0223d1e0(0x12);
        InitSetupWindow(0xE, 1, 1, -1, 0);
        target_02229820();
        target_0222de28(target_022382a4);
        return;
    }
}

void ov030_02237efc_usa_m2c(void) {
    target_02229e60(&target_022514cc, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02238110_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_0225575c == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_02229564();
    target_0224312c(0);
    if (target_0225575c == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_0222e50c();
    if (target_0225575c == 0) {
        target_0222de38(2, 1);
        target_0222de28(target_02239bb0);
        return;
    }
    target_0222de38(0, 0);
    target_0222de28(target_022382f0);
}

s32 ov030_02237a88_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_022382f0_usa_m2c(void) {
    target_02255760 = 0;
    target_0223832c();
    target_0222a37c();
    target_02229f28(0x26);
    target_0223d1e0(0x10);
    target_0222de28(target_022383ac);
}

void ov030_02237d08_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255758 == 0) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_02229564();
    target_0224312c(0);
    if (target_02255758 == 0) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255758 == 0) {
        target_0222e50c();
        target_0222de38(2, 1);
        target_0222de28(target_02239bb0);
        return;
    }
    target_0222de38(0, 0);
    target_0222de28(target_02237ec0);
}

void ov030_02237b98_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(1);
    target_0222de28(target_02237bc4);
}

