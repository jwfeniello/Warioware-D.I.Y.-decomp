/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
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


 target_02050014();
 target_02050028();
 gsifree();
 target_02069ec4();
 target_0206b168();
extern M2C_UNK *target_021ccd94;
extern M2C_UNK target_020c5a00;
extern M2C_UNK target_021ccda4;
extern s32 target_020673d4();
extern s32 target_020675b0();
extern s32 target_02067660();
extern s32 target_021ccd98;
extern s32 target_021ccd9c;
s32 target_0205e918();
s32 target_020655d0();

s32 main_020678dc_usa_m2c(s8 **arg0, s32 arg1, s32 arg2, s32 arg3, M2C_UNK (*arg4)(s8 **, s32 *), s32 arg5) {
    s32 *sp4;
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = target_020675b0(arg0, &sp4, 9);
    if (temp_r0 != 0) {
        return temp_r0;
    }
    M2C_FIELD(sp4, s32 *, 0x14C) = arg1;
    M2C_FIELD(sp4, s32 *, 0x150) = arg2;
    var_r0 = target_02067660(arg0, sp4, arg3, arg4, arg5);
    if (var_r0 == 0) {
        var_r0 = 0;
    }
    return var_r0;
}

void main_0206a260_usa_m2c(s8 **arg0, s8 *arg1) {
    target_02069ec4(*arg0, arg1, 0x100);
}

void main_0206a830_usa_m2c(void) {
    if (M2C_FIELD(&target_020c5a00, s32 *, 4) != -1) {
        target_02050028(M2C_FIELD(&target_020c5a00, s32 *, 4), 2);
        target_02050014(M2C_FIELD(&target_020c5a00, s32 *, 4));
    }
    M2C_FIELD(&target_020c5a00, s32 *, 4) = -1;
    target_0206b168();
    if (M2C_FIELD(&target_021ccda4, s32 *, 0x28) == 0) {
        return;
    }
    gsifree();
    M2C_FIELD(&target_021ccda4, s32 *, 0x28) = 0;
    M2C_FIELD(&target_021ccda4, s32 *, 0x18) = 0;
    M2C_FIELD(&target_021ccda4, s32 *, 8) = 0;
}

s32 main_02067660_usa_m2c(s8 **arg0, s32 *arg1, s32 arg2, M2C_UNK (*arg3)(s8 **, s32 *), s32 arg4) {
    void *spC;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s8 *temp_r4;

    temp_r4 = *arg0;
    M2C_FIELD(temp_r4, s32 *, 0x238) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x238) + 1);
    temp_r0_3 = target_020655d0(arg0, 3, arg1, &spC, arg2, arg3, arg4);
    if (temp_r0_3 != 0) {
        return temp_r0_3;
    }
    temp_r0_2 = target_020673d4(arg0, spC);
    if (temp_r0_2 != 0) {
        return temp_r0_2;
    }
    if (M2C_FIELD(spC, s32 *, 8) != 0) {
        temp_r0 = target_0205e918(arg0, M2C_FIELD(spC, s32 *, 0x18));
        if (temp_r0 != 0) {
            return temp_r0;
        }
    }
    return 0;
}

s32 * main_0206a718_usa_m2c(s32 arg0, s32 arg1) {
    M2C_FIELD(&target_021ccd94, s32 *, 8) = arg0;
    M2C_FIELD(&target_021ccd94, s32 *, 0xC) = arg1;
    return &target_021ccd9c;
}

s32 * main_0206a700_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_021ccd94, s32 *, 4) = arg0;
    return &target_021ccd98;
}

