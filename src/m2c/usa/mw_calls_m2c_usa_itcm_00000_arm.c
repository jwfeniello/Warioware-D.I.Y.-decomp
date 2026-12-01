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


 target_01ff82f0();
 target_01ff83b0();
 target_01ff8488();
 target_01ff8740();
 target_01ff87fc();
 target_01ff88b4();
 target_01ff8954();
 target_02002b00();
 target_020955c4();
extern M2C_UNK target_020c88a4;
s32 target_02008ac0();

void itcm_01ff8724_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    target_01ff8740(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void itcm_01ff8488_usa_m2c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_lr;
    s32 var_r4;
    u32 temp_ip;

    var_r4 = arg4;
    if (var_r4 != 0) {
        temp_lr = M2C_FIELD(arg0, s32 *, 4);
        if ((temp_lr != 0) && (var_r4 != 0)) {
            temp_ip = M2C_FIELD(arg0, u32 *, 8);
            if ((u32) (arg1 + var_r4) > temp_ip) {
                var_r4 = temp_ip - arg1;
            }
            target_020955c4(arg2 + arg3, temp_lr + arg1, var_r4);
        }
    }
}

void itcm_01ff88b4_usa_m2c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_r4 == 0) {
        return;
    }
    if (arg1 & 0x10) {
        target_02002b00(&target_020c88a4, arg3 + target_02008ac0(arg1 & ~0x20), arg2 + temp_r4, arg4, 1);
    }
    if (!(arg1 & 0x20)) {
        return;
    }
    target_02002b00(&target_020c88a4, arg3 + target_02008ac0(arg1 & ~0x10), arg2 + temp_r4, arg4, 1);
}

void * itcm_01ff8230_usa_m2c(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, s32 *, 8) == M2C_FIELD(arg0, s32 *, 8)) && (M2C_FIELD(arg1, u16 *, 0x14) == M2C_FIELD(arg0, u16 *, 0x14))) {
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        target_01ff8488(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    } else {
        M2C_FIELD(arg0, u16 *, 0x14) = (u16) M2C_FIELD(arg1, u16 *, 0x14);
        target_01ff82f0(arg0, M2C_FIELD(arg1, s32 *, 0xC), M2C_FIELD(arg1, u32 *, 0x10));
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x18);
        M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg1, s32 *, 0x20);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) M2C_FIELD(arg1, s32 *, 0x1C);
        M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg1, s32 *, 0x24);
        target_01ff8488(arg0, 0, M2C_FIELD(arg1, s32 *, 4), 0, M2C_FIELD(arg1, s32 *, 8));
    }
    return arg0;
}

void itcm_01ff8398_usa_m2c(void *arg0, s32 arg1) {
    target_01ff83b0(arg0, 0, arg1, M2C_FIELD(arg0, s32 *, 8));
}

void itcm_01ff8938_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    target_01ff8954(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void itcm_01ff87cc_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    target_01ff87fc(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

void itcm_01ff8740_usa_m2c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    if ((temp_r4 != 0) && (arg4 != 0)) {
        if (arg1 & 0x10) {
            target_02002b00(&target_020c88a4, arg2 + temp_r4, arg3 + target_02008ac0(arg1 & ~0x20), arg4, 1);
        }
        if (!(arg1 & 0x20)) {
            return;
        }
        target_02002b00(&target_020c88a4, arg2 + temp_r4, arg3 + target_02008ac0(arg1 & ~0x10), arg4, 1);
    }
}

void itcm_01ff8898_usa_m2c(void *arg0, s32 arg1, s32 arg2) {
    target_01ff88b4(arg0, arg1, 0, arg2, M2C_FIELD(arg0, s32 *, 8));
}

