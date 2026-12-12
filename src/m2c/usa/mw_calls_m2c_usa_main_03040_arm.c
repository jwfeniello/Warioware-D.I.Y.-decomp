/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyAsm target_020956d8
#define WakeThreadIfNotDone target_020933e0
#define OS_Sleep target_020936b0
#define OS_GetProcMode target_02094bd0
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


 target_020785c4();
 target_02078ad8();
 target_02078b48();
 target_02079d1c();
 target_0207a024();
 target_0207a4fc();
 target_0207a50c();
 target_0207a524();
 target_0207a53c();
 target_0207df4c();
 target_0207e024();
 target_0207e1bc();
 target_0207e1f8();
 target_02087264();
 WakeThreadIfNotDone();
 OS_Sleep();
 DisableIrq();
 SetIrqDisableBit();
 MemCopyAsm();
extern M2C_UNK target_021cdba4;
extern s32 target_02079ce8();
extern s32 target_0207a104();
extern s32 target_021cd948;
extern s32 target_021cd94c;
extern s32 target_021cd950;
extern s32 target_021cdb94;
extern void *target_021cd9b0;
extern void *target_021cd9b4;
s32 target_0207a358();
s32 target_0207a59c();
s32 target_0207a5d0();
s32 target_0207b2a8();
s32 target_0207fa58();
s32 OS_GetProcMode();

s32 main_02079cb8_usa_m2c(void *arg0) {
    s32 var_r1;
    s8 temp_r0;

    var_r1 = 1;
    temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x73);
    if ((temp_r0 != 0) && (temp_r0 != 4)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        target_0207e1bc();
    }
    return 0;
}

void main_0207a4e4_usa_m2c(void *arg0) {
    target_0207a4fc(&target_021cd9b0, arg0);
}

void main_0207a524_usa_m2c(void *arg0) {
    target_0207a53c(&target_021cd9b0, arg0);
}

void main_0207a50c_usa_m2c(void *arg0) {
    target_0207a4fc(&target_021cd9b4, arg0);
}

void main_0207a64c_usa_m2c(M2C_UNK arg0, void *arg1) {
    u16 temp_r2;
    u32 temp_lr;

    temp_r2 = M2C_FIELD(arg1, u16 *, 2);
    temp_lr = M2C_FIELD(arg1, u32 *, 4);
    target_02078b48(arg0, (u16) ((u8) ((s32) temp_r2 >> 8) | ((temp_r2 << 8) & 0xFF00)), ((temp_lr << 0x18) & 0xFF000000) | (((temp_lr << 8) & 0xFF0000) | ((u8) (temp_lr >> 0x18) | ((temp_lr >> 8) & 0xFF00))));
}

s32 main_0207a324_usa_m2c(s32 arg0, s32 arg1) {
    if (target_0207a358() == 0) {
        return -0x27;
    }
    M2C_FIELD(&target_021cdba4, s32 *, 0) = arg0;
    M2C_FIELD(&target_021cdba4, s32 *, 4) = arg1;
    return 0;
}

s32 main_0207a2d8_usa_m2c(s32 arg0) {
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;

    temp_r5 = DisableIrq();
    temp_r6 = M2C_FIELD(&target_021cdba4, s32 *, 0);
    temp_r7 = M2C_FIELD(&target_021cdba4, s32 *, 4);
    M2C_FIELD(&target_021cdba4, s32 *, 0) = 0;
    M2C_FIELD(&target_021cdba4, s32 *, 4) = 0;
    temp_r4 = target_0207fa58(arg0);
    M2C_FIELD(&target_021cdba4, s32 *, 0) = temp_r6;
    M2C_FIELD(&target_021cdba4, s32 *, 4) = temp_r7;
    SetIrqDisableBit(temp_r5);
    return temp_r4;
}

s32 main_02079ce8_usa_m2c(s32 arg0) {
    if ((arg0 >= 0) && (target_0207a59c() != 0) && (target_0207a5d0(arg0) == 0)) {
        return 1;
    }
    return 0;
}

s32 main_0207a358_usa_m2c(void) {
    if (target_021cdb94 == 0) {
        if (((target_021cd94c & 3) == 1) && (OS_GetProcMode() != 0x12)) {
            OS_Sleep(0xA);
        }
    } else if (target_021cd948 == 0) {
        target_021cd948 = target_021cdb94;
    }
    return target_021cdb94;
}

void main_0207a620_usa_m2c(M2C_UNK arg0, void *arg1) {
    u16 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u16 *, 2);
    target_02078ad8(arg0, (u16) ((u8) ((s32) temp_r1 >> 8) | ((temp_r1 << 8) & 0xFF00)));
}

s32 main_02079dec_usa_m2c(void *arg0) {
    s32 temp_r5;
    s32 var_r0;
    s32 var_r1;
    s8 temp_r0;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 4);
    var_r1 = 1;
    temp_r0 = M2C_FIELD(temp_r4, s8 *, 0x73);
    if ((temp_r0 != 0) && (temp_r0 != 4)) {
        var_r1 = 0;
    }
    if (var_r1 != 0) {
        WakeThreadIfNotDone(M2C_FIELD(temp_r4, s32 *, 0x68) + 0x20);
        target_0207e1bc();
        target_0207e1f8();
        target_0207e024();
    }
    target_0207df4c();
    M2C_FIELD(temp_r4, s16 *, 0x70) = (s16) (M2C_FIELD(temp_r4, s16 *, 0x70) & ~6);
    if (M2C_FIELD(temp_r4, s8 *, 0x73) == 2) {
        var_r0 = M2C_FIELD(temp_r4, s32 *, 0x68);
    } else {
        var_r0 = M2C_FIELD(temp_r4, s32 *, 0x64);
    }
    target_020785c4(var_r0, 0);
    temp_r5 = DisableIrq();
    target_0207a524(temp_r4);
    target_0207a50c(temp_r4);
    SetIrqDisableBit(temp_r5);
    M2C_FIELD(temp_r4, s16 *, 0x70) = (s16) (M2C_FIELD(temp_r4, s16 *, 0x70) | 0x20);
    return 0;
}

s32 main_0207a1ac_usa_m2c(void) {
    s32 var_r4;

    if (target_021cd950 != 0) {
        var_r4 = target_0207a104();
        if (var_r4 == 0) {
            target_02079d1c(target_021cd950);
            if (target_02079ce8(target_021cd950) != 0) {
                target_021cd950 = 0;
            }
            var_r4 = -0x1A;
        }
        target_0207a024();
    } else if (target_0207b2a8() == 0) {
        var_r4 = -0x1A;
    } else {
        target_02087264(0);
        var_r4 = 0;
    }
    return var_r4;
}

void main_0207a584_usa_m2c(void *arg0) {
    target_0207a53c(&target_021cd9b4, arg0);
}

s32 main_02079b74_usa_m2c(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5;

    var_r4 = M2C_FIELD(arg2, s32 *, 0x14);
    var_r5 = M2C_FIELD(arg2, s32 *, 0x1C);
    if (var_r4 > arg1) {
        var_r4 = arg1;
        var_r5 = 0;
    } else {
        temp_r0 = arg1 - var_r4;
        if (var_r5 > temp_r0) {
            var_r5 = temp_r0;
        }
    }
    if (var_r4 > 0) {
        MemCopyAsm(M2C_FIELD(arg2, s32 *, 0x10), arg0, var_r4);
        M2C_FIELD(arg2, s32 *, 0x10) = (s32) (M2C_FIELD(arg2, s32 *, 0x10) + var_r4);
        M2C_FIELD(arg2, s32 *, 0x14) = (s32) (M2C_FIELD(arg2, s32 *, 0x14) - var_r4);
    }
    if (var_r5 > 0) {
        MemCopyAsm(M2C_FIELD(arg2, s32 *, 0x18), arg0 + var_r4, var_r5);
        M2C_FIELD(arg2, s32 *, 0x18) = (s32) (M2C_FIELD(arg2, s32 *, 0x18) + var_r5);
        M2C_FIELD(arg2, s32 *, 0x1C) = (s32) (M2C_FIELD(arg2, s32 *, 0x1C) - var_r5);
    }
    return var_r4 + var_r5;
}

