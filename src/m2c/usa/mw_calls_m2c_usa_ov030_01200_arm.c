/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadBgScreenDataD target_02091c04
#define SaveNetworkProfile target_0223cadc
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


 target_02229cf4();
 target_02229dc8();
 target_02229e60();
 target_02229ea0();
 target_02229ef0();
 target_02229f28();
 target_0222a320();
 target_0222a37c();
 target_0222de28();
 target_0222de38();
 target_0222de74();
 target_0222de88();
 target_0223a7e4();
 target_0223aa80();
 target_0223acbc();
 target_0223aed8();
 target_0223c11c();
 SaveNetworkProfile();
 target_0223d1e0();
 target_0223d7c8();
 target_022429e0();
 target_0224312c();
 target_02243524();
extern M2C_UNK target_0209182c;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern M2C_UNK target_02251674;
extern M2C_UNK target_02251688;
extern M2C_UNK target_0225169c;
extern M2C_UNK target_022516b0;
extern M2C_UNK target_022516c8;
extern M2C_UNK target_022516e0;
extern s8 target_0225578c;
extern u8 target_02255784;
extern u8 target_02255788;
s32 target_0223dcf0();
s32 target_022429bc();
void target_0222e98c();
void target_0223538c();
void target_0223a850();
void target_0223a914();
void target_0223aaec();
void target_0223ad3c();
void target_0223af80();
void target_0223b010();

void ov030_0223aa28_usa_m2c(void) {
    s32 sp0;

    target_0223c11c();
    target_0222de88(0, &sp0);
    target_0223aa80();
    target_02229cf4(0x31, -1, 0);
    if (sp0 != 2) {
        target_0222a37c();
    }
    if (sp0 == 1) {
        SaveNetworkProfile();
    }
    target_0222de28(target_0223aaec);
}

void ov030_0223acbc_usa_m2c(void) {
    target_02229e60(&target_0225169c, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223aa80_usa_m2c(void) {
    target_02229e60(&target_02251688, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223ae88_usa_m2c(void) {
    target_0225578c = 0;
    target_0223aed8();
    target_0222a320(8);
    target_02229cf4(0x38, -1, 0);
    target_02229ea0(1);
    target_02229f28(0x27);
    target_0222de28(target_0223af80);
}

void ov030_0223a914_usa_m2c(void) {
    s32 sp0;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    if (target_0223dcf0() == 0) {
        return;
    }
    target_0224312c(0);
    target_02229dc8();
    target_02243524(1, 1);
    target_02243524(0, 0x15);
    target_0222de38(2, 1);
    target_0222de88(0, &sp0);
    if (sp0 == 0) {
        target_0222de74(0, 0);
        target_0222de28(target_0223538c);
        return;
    }
    target_0222de28(target_0222e98c);
}

void ov030_0223a8bc_usa_m2c(void) {
    s32 sp0;

    target_0222de88(0, &sp0);
    if (sp0 != 0) {
        target_0223d7c8();
    }
    target_022429e0(3, 1, 1, 8);
    target_022429e0(3, 0, 0x15, 8);
    target_0222de28(target_0223a914);
}

void ov030_0223a7e4_usa_m2c(void) {
    target_02229e60(&target_02251674, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_0223a7b4_usa_m2c(void) {
    target_02255784 = 0;
    target_0223a7e4();
    target_02229f28(0x2D);
    target_0222de28(target_0223a850);
}

void ov030_0223afd4_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(6);
    target_0222de28(target_0223b010);
}

void ov030_0223ac7c_usa_m2c(void) {
    target_02255788 = 0;
    target_0223acbc();
    target_0222a320(8);
    target_02229f28(0x29);
    target_0223d1e0(0x10);
    target_0222de28(target_0223ad3c);
}

void ov030_0223aed8_usa_m2c(void) {
    target_02229e60(&target_022516b0, &LoadBgCharDataE);
    target_02229e60(&target_022516c8, &target_0209182c);
    target_02229e60(&target_022516e0, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

