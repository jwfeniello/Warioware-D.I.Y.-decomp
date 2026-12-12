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


 target_02229494();
 target_02229764();
 target_02229820();
 target_02229cf4();
 target_02229e60();
 target_02229ea0();
 target_02229ef0();
 target_02229f28();
 target_0222a37c();
 target_0222a3ec();
 target_0222de28();
 target_0222de88();
 target_0223a3f4();
 target_0223a49c();
 target_0223d1e0();
 target_0223d7c8();
 target_022429e0();
 target_02242be0();
 target_022434d0();
extern M2C_UNK target_0209182c;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK target_02251630;
extern M2C_UNK target_02251648;
extern M2C_UNK target_02251660;
extern M2C_UNK target_02255774;
extern s8 target_0225577c;
extern u8 target_0225576c;
s32 target_022429bc();
void * target_0223c5d8();
void target_02239178();
void target_02239428();
void target_022394ac();
void target_02239e50();
void target_0223a0ec();
void target_0223a53c();
void target_0223a5a8();

void ov030_0223a3f4_usa_m2c(void) {
    target_02229e60(&target_02251630, &LoadBgCharDataE);
    target_02229e60(&target_02251648, &target_0209182c);
    target_02229e60(&target_02251660, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02239428_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if ((M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 1) && ((M2C_FIELD(&target_0225576c, u8 *, 0) == 3) || (M2C_FIELD(target_0223c5d8(), u8 *, 0xE7) != 0xFF))) {
        target_02229764();
    }
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 0x14, 8);
    target_0222de28(target_022394ac);
}

void ov030_02239e14_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(0);
    target_0222de28(target_02239e50);
}

void ov030_022393ec_usa_m2c(void) {
    if (M2C_FIELD(M2C_FIELD(&target_0225576c, void **, 4), u8 *, 0x1D) == 2) {
        target_0223d7c8();
    }
    target_02229820();
    target_02242be0(8);
    target_0222de28(target_02239428);
}

void ov030_0223a368_usa_m2c(void) {
    s32 sp0;

    target_0225577c = 0;
    target_0223a3f4();
    target_0222de88(0, &sp0);
    if (sp0 == 0) {
        target_02229cf4(0x31, -1, 0);
    }
    target_02229ea0(2);
    if (sp0 == 0) {
        target_0222a37c();
    }
    target_02229f28(0x2C);
    target_02229494(0);
    target_0223a49c();
    target_0222a3ec(0);
    target_0223d1e0(0xC);
    target_0222de28(target_0223a53c);
}

void ov030_0223913c_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(0);
    target_0222de28(target_02239178);
}

void ov030_0223a53c_usa_m2c(void) {
    s32 sp0;

    target_022429e0(2, 0, 0x15, 8);
    target_022434d0(0, 0x15);
    target_0222de88(0, &sp0);
    if (sp0 == 0) {
        target_022429e0(2, 1, 1, 8);
        target_022434d0(1, 1);
    }
    target_0222de28(target_0223a5a8);
}

void ov030_0223a088_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (M2C_FIELD(&target_02255774, u8 *, 2) != 0) {
        target_02229764();
    }
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 0x14, 8);
    target_0222de28(target_0223a0ec);
}

