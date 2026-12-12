/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeEntryListWithCallbacks target_0204f7b8
#define gsifree target_0205122c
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


 FreeEntryListWithCallbacks();
 target_0204fea4();
 gsifree();
 target_0206c1f4();
 target_0206c250();
 target_0206c4d8();
 target_0206c918();
 target_0206eb80();
extern s32 target_0206c2f0();
extern s32 target_0206c394();
extern s32 target_0206c400();
extern s32 target_0206c43c();
extern s32 target_021cd1d4;
void target_0206c928();

void main_0206c680_usa_m2c(void) {
    target_0206c1f4();
}

void main_0206c918_usa_m2c(void *arg0) {
    target_0206c4d8(arg0, 1);
}

void main_0206c938_usa_m2c(void *arg0) {
    if (target_021cd1d4 == 1) {
        return;
    }
    target_021cd1d4 = 1;
    target_0204fea4(M2C_FIELD(arg0, s32 *, 0xC), target_0206c928, 0);
    target_021cd1d4 = 0;
}

void main_0206c68c_usa_m2c(void) {
    target_0206c250();
}

void main_0206c674_usa_m2c(void) {
    target_0206eb80();
}

void main_0206c928_usa_m2c(void **arg0) {
    target_0206c918(*arg0);
}

s32 main_0206c470_usa_m2c(void *arg0, s32 arg1) {
    if (target_0206c2f0() == 0) {
        return 0;
    }
    if (target_0206c43c(arg0, arg1) == 0) {
        return 0;
    }
    if (target_0206c394(arg0, arg1) == 0) {
        return 0;
    }
    if (target_0206c400(arg0, arg1) != 0) {
        return 1;
    }
    return 0;
}

void main_0206c584_usa_m2c(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x38) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x44) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x50) != 0) {
        gsifree();
    }
    if (M2C_FIELD(arg0, s32 *, 0x5C) != 0) {
        FreeEntryListWithCallbacks();
    }
    if (M2C_FIELD(arg0, s32 *, 0x60) != 0) {
        FreeEntryListWithCallbacks();
    }
    if (M2C_FIELD(arg0, s32 *, 0x98) != 0) {
        FreeEntryListWithCallbacks();
    }
    if (M2C_FIELD(arg0, s32 *, 0x9C) != 0) {
        FreeEntryListWithCallbacks();
    }
    gsifree(arg0);
}

