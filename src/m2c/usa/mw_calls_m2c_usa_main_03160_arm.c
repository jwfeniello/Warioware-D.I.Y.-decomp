/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


 target_0207cd58();
 target_0207cd6c();
 target_0207df64();
 target_0207df90();
 target_0207dff0();
 target_0207e024();
 target_0207e47c();
 target_02093548();
extern M2C_UNK target_021d4680;
extern s32 target_0207ef70();
extern s32 target_0207f034();
extern s32 target_0207f13c();
extern u8 target_021cdb44;

void main_0207df4c_usa_m2c(void) {
    M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s32 *, 0xA4) = 0;
}

void main_0207df38_usa_m2c(s16 *arg0) {
    M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s16 **, 0xA4) = arg0;
}

s32 main_0207f48c_usa_m2c(void) {
    s32 temp_r0;
    s32 var_r5;

    target_0207dff0();
    target_0207df64();
    target_0207df90(0x44U, 0x43U, -1);
    var_r5 = 0;
loop_1:
    temp_r0 = target_0207f13c(target_0207ef70(), var_r5);
    if (temp_r0 != 1) {
        var_r5 += 1;
        if (var_r5 < 4) {
            goto loop_1;
        }
    }
    target_0207e024();
    if (temp_r0 == 1) {
        return 1;
    }
    return 0;
}

void main_0207e044_usa_m2c(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xA4) = (s32) M2C_FIELD(M2C_FIELD(&target_021d4680, void **, 4), s32 *, 0xA4);
}

void main_0207e540_usa_m2c(s32 arg0, u32 arg1, s32 arg2, u32 arg3, void *arg4, s32 arg5) {
    if ((target_0207e47c(arg0, arg1, arg4, arg5) != 0) && (arg3 != 0)) {
        target_0207e47c(arg2, arg3, arg4, 0);
    }
}

s32 main_0207f924_usa_m2c(u8 *arg0, u8 **arg1) {
    s32 var_ip;
    u8 *var_r0;
    u8 temp_r3;

    var_r0 = arg0;
    *arg1 = var_r0;
    var_ip = 0;
loop_1:
    temp_r3 = *var_r0 - 0x30;
    if ((u32) temp_r3 <= 9U) {
        var_ip = (0xA * var_ip) + temp_r3;
        var_r0 += 1;
        *arg1 = var_r0;
        goto loop_1;
    }
    return var_ip;
}

s32 main_0207f4e4_usa_m2c(u32 *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r7;
    u32 temp_r1;

    target_0207dff0();
    target_0207df64();
    if (arg1 == 1) {
        target_0207df90(0x44U, 0x43U, M2C_FIELD(&target_021cdb44, s32 *, 0x20));
    } else {
        target_0207df90(0x44U, 0x43U, -1);
    }
    var_r7 = 0;
loop_4:
    temp_r0 = target_0207f13c(target_0207f034(arg1), var_r7);
    if (temp_r0 == 0) {
        var_r7 += 1;
        if (var_r7 < 4) {
            goto loop_4;
        }
    }
    target_0207e024();
    if (temp_r0 == 2) {
        *arg0 = (u32) M2C_FIELD(&target_021cdb44, u32 *, 0x4C) >> 1;
        M2C_FIELD(&target_021cdb44, u32 *, 0x38) = (u32) ((u32) (M2C_FIELD(&target_021cdb44, u32 *, 0x4C) * 3) >> 3);
        return 1;
    }
    temp_r1 = (u32) M2C_FIELD(&target_021cdb44, u32 *, 0x38) >> 1;
    M2C_FIELD(&target_021cdb44, u32 *, 0x38) = temp_r1;
    *arg0 = temp_r1;
    switch (arg1) {
    case 1:
        if (temp_r1 < 0x3CU) {
            *arg0 = 1;
            M2C_FIELD(&target_021cdb44, u32 *, 0x38) = (u32) ((u32) M2C_FIELD(&target_021cdb44, u32 *, 0x4C) >> 3);
        }
        break;
    case 2:
        if (temp_r1 < 0x3CU) {
            *arg0 = 1;
        }
        break;
    }
    return 0;
}

void main_0207e16c_usa_m2c(void *arg0) {
    u8 temp_r1;

    target_02093548();
    temp_r1 = M2C_FIELD(arg0, u8 *, 8);
    if ((u32) (u8) (temp_r1 + 0xFD) <= 1U) {
        target_0207cd6c(arg0, 0x19);
        M2C_FIELD(arg0, u8 *, 8) = 7U;
        return;
    }
    if (temp_r1 == 0) {
        return;
    }
    target_0207cd58(arg0, 0x1A);
}

