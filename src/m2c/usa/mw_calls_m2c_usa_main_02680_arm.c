/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetField00 target_0204f800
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


 target_0206ca30();
 target_0206e704();
extern s32 target_0206c9fc();
extern s32 target_0206cad4();
extern s32 target_0206cb14();
s32 GetField00();
s32 target_0206bb64();
s32 target_0206bc0c();
s32 target_0206be98();

s32 main_0206cc10_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    if ((temp_r0 != 5) && (temp_r0 != 6)) {
        return 1;
    }
    if (GetField00(M2C_FIELD(arg0, s32 *, 0x9C)) != 0) {
        if (target_0206be98(arg0, 0, arg1, arg2, 0) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    if (target_0206bc0c(arg0, arg1, arg2, 0) != 0) {
        return 1;
    }
    return 0;
}

s32 main_0206cfd0_usa_m2c(void *arg0) {
    s32 var_r0;

    if (M2C_FIELD(arg0, s32 *, 0xC) != 1) {
        if ((s32) target_0206cad4() != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = 5;
    if (target_0206bb64(arg0, 0, 0, 0) != 0) {
        return 1;
    }
    return 0;
}

void main_0206d1cc_usa_m2c(void *arg0, void *arg1) {
    target_0206ca30(M2C_FIELD(arg0, u16 *, 0xC), M2C_FIELD(arg1, u16 *, 0xC));
}

s32 main_0206d670_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;

    if (arg2 != 2) {
        if ((s32) target_0206cad4() != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    if (target_0206cb14(arg0, target_0206c9fc(arg1, 0)) != 0) {
        return 1;
    }
    return 0;
}

void main_0206d798_usa_m2c(void) {
    target_0206e704();
}

