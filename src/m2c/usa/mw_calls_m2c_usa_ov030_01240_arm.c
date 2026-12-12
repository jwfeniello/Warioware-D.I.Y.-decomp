/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyHalfwords target_020954f0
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


 LoadBgScreenDataD();
 CopyHalfwords();
 target_02229564();
 target_02229764();
 target_02229808();
 target_02229dc8();
 target_02229e60();
 target_02229ef0();
 target_0222de28();
 target_0222de38();
 target_0223c0ac();
 target_0223d1e0();
 target_0223d248();
 target_0223df68();
 target_0223e04c();
 target_022429e0();
 target_0224312c();
 target_02243524();
 target_02244b80();
 target_02244c28();
M2C_UNK target_0209182c();
M2C_UNK LoadBgCharDataE();
extern M2C_UNK target_022516f4;
extern M2C_UNK target_0225170c;
extern M2C_UNK target_02251724;
extern s32 *target_02255794;
extern u8 target_0225578c;
extern u8 target_02255790;
s32 target_02229794();
s32 target_022297dc();
s32 target_0223e818();
s32 target_022429bc();
void target_02238e70();
void target_0223ac7c();
void target_0223ae88();
void target_0223b15c();
void target_0223b3d0();
void target_0223b3f8();
void target_0223b494();
void target_0223b520();
void target_0223b614();
void target_0223b99c();
void target_0223b9f4();

void ov030_0223b9f4_usa_m2c(M2C_UNK arg0) {
    CopyHalfwords(M2C_FIELD(&target_02255794, M2C_UNK **, 4), (M2C_UNK *)0x05000000, 0x200);
    target_02244c28(1, arg0);
}

void ov030_0223b448_usa_m2c(void) {
    if (target_02255790 != 0) {
        return;
    }
    if (target_02229794() != 0) {
        return;
    }
    target_02255790 = 2;
    target_0223d248();
    target_0223d1e0(7);
    target_0222de28(target_0223b494);
}

void ov030_0223b99c_usa_m2c(M2C_UNK arg0) {
    CopyHalfwords(M2C_FIELD(&target_02255794, M2C_UNK **, 4), M2C_FIELD(&target_02255794, M2C_UNK **, 8), 0x20);
    target_02244c28(1, arg0);
}

void ov030_0223bb60_usa_m2c(void) {
    target_0223c0ac();
}

void ov030_0223b4b4_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if ((u32) (u8) (target_02255790 + 0xFE) <= 1U) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_0223b520);
}

s32 ov030_0223b214_usa_m2c(void) {
    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 1;
    }
    return 0;
}

void ov030_0223b7a8_usa_m2c(void) {
    if (target_0223e818() != 0) {
        return;
    }
    if (target_02255790 == 1) {
        target_0222de28(target_0223b494);
        return;
    }
    target_0223d1e0(0xB);
    target_02229808();
    target_02255790 = 0;
    target_0223e04c(target_0223b614);
    target_0222de28(target_0223b3f8);
}

void ov030_0223b0f8_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    target_02229764();
    if (target_0225578c == 0) {
        target_022429e0(3, 1, 1, 8);
    }
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_0223b15c);
}

void ov030_0223b3a4_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(2);
    target_0222de28(target_0223b3d0);
}

void ov030_0223b960_usa_m2c(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(&target_02255794, s32 *, 4) = (s32) (arg0 + (arg1 << 5));
    M2C_FIELD(&target_02255794, s32 *, 8) = (s32) ((arg2 << 5) + 0x05000000);
    target_02244b80(1, target_0223b99c, 0, 0x78);
}

void ov030_0223b2c8_usa_m2c(void) {
    target_02229e60(&target_022516f4, LoadBgCharDataE);
    target_02229e60(&target_0225170c, target_0209182c);
    target_02229e60(&target_02251724, LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223b520_usa_m2c(void) {
    if (target_022429bc(0) != 0) {
        return;
    }
    if ((target_02255790 == 2) && (target_022429bc(1) != 0)) {
        return;
    }
    if (target_022297dc() == 0) {
        return;
    }
    target_0223df68();
    target_02229564();
    target_0224312c(0);
    if ((u32) (u8) (target_02255790 + 0xFE) <= 1U) {
        target_02229dc8();
        target_02243524(1, 1);
    }
    target_02243524(0, 0x15);
    if (target_02255790 == 2) {
        target_0222de38(2, 1);
        target_0222de28(target_02238e70);
        return;
    }
    if (target_02255790 == 3) {
        target_0222de38(2, 1);
        target_0222de28(target_0223ae88);
        return;
    }
    target_0222de38(0, 0);
    target_0222de28(target_0223ac7c);
}

void ov030_0223b9c8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_02255794, s32 *, 4) = arg0;
    target_02244b80(1, target_0223b9f4, 0, 0x78);
}

