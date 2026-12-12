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


 target_02229e60();
 target_02229ef0();
 target_0222c23c();
 target_0222c5c0();
 target_0222c5d4();
 target_0222c5e8();
 target_0222de28();
 target_0223d1e0();
extern M2C_UNK target_0209182c;
extern M2C_UNK target_020918d8;
extern M2C_UNK LoadBgScreenDataD;
extern M2C_UNK LoadBgCharDataE;
extern s32 *target_02255744;
extern u8 target_02251368;
extern u8 target_0225137c;
extern u8 target_02251394;
extern u8 target_022513ac;
extern u8 target_022513dc;
extern void *target_02255740;
s32 target_022346d8();
s32 target_0223e818();
s32 target_022429bc();
void target_0223378c();
void target_0223430c();
void target_02234398();
void target_022351d0();

void ov030_0223430c_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_0222c23c();
    target_0223d1e0(0x14);
    if (M2C_FIELD(target_02255744, u8 *, 0x14) == 0) {
        target_0222c5c0(0);
        target_0222c5e8(0);
    } else {
        if (target_022346d8(0x1A) != 0) {
            target_0222c5d4(0);
        }
        target_0222c5e8(0);
    }
    target_0222de28(target_02234398);
}

void ov030_022341fc_usa_m2c(void) {
    target_02229e60(&target_02251368, &target_020918d8);
    target_02229e60(&target_0225137c, &LoadBgCharDataE);
    target_02229e60(&target_02251394, &target_0209182c);
    target_02229e60(&target_022513ac, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 2;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02234044_usa_m2c(void) {
    s32 *temp_r3;

    if (target_0223e818() != 0) {
        return;
    }
    temp_r3 = M2C_FIELD(target_02255740, s32 **, 4);
    *temp_r3 &= 0xC1FFFCFF;
    target_0222de28(target_0223378c);
}

void ov030_02234d0c_usa_m2c(void) {
    s32 *temp_r3;

    if (target_0223e818() != 0) {
        return;
    }
    temp_r3 = M2C_FIELD(target_02255744, s32 **, 4);
    *temp_r3 &= 0xC1FFFCFF;
    target_0222de28(target_0223430c);
}

void ov030_02234d6c_usa_m2c(void) {
    target_02229e60(&target_022513dc, &LoadBgScreenDataD);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3);
    *(u16 *)0x04000008 = (*(u16 *)0x04000008 & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3);
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (u16) ((M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3);
}

void ov030_02235194_usa_m2c(void) {
    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02229ef0(4);
    target_0222de28(target_022351d0);
}

