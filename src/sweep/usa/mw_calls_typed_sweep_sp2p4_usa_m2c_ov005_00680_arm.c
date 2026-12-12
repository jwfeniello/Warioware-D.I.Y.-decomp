/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferPromptChoiceState ov005_021fe940_usa_m2c_sweep_sp2p4_natural
#define HandleTransferChannelChoiceState ov005_021ffa80_usa_m2c_sweep_sp2p4_natural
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))


s32 HandleTransferPromptChoiceState(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r1;
    s32 temp_r4;
    s32 var_ip;
    s32 var_lr;
    s32 var_r2;
    void *var_r1;
    void *var_r4;

    if (arg2 == 0) {
        var_ip = 1;
    } else {
        var_ip = 0;
    }
    if (arg3 == 0) {
        var_lr = 1;
    } else {
        var_lr = 0;
    }
    var_r2 = 0;
    if (arg2 != 0) {
        if (arg1 != 0) {
            var_r4 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0x98;
        } else {
            var_r4 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0xC;
        }
        temp_r4 = M2C_FIELD(var_r4, s32 *, 4);
        switch (temp_r4) {
        case 3:
            var_ip = 1;
            break;
        case 0:
        case 4:
            var_r2 = 1;
            break;
        }
    }
    if (arg3 != 0) {
        if (arg1 != 0) {
            var_r1 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0xE4;
        } else {
            var_r1 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0x58;
        }
        temp_r1 = M2C_FIELD(var_r1, s32 *, 4);
        switch (temp_r1) {
        case 3:
            var_lr = 1;
            break;
        case 0:
        case 4:
            var_r2 = 1;
            break;
        }
    }
    if (var_r2 != 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
    }
    if ((var_ip != 0) && (var_lr != 0)) {
        return 1;
    }
    return 0;
}

s32 HandleTransferChannelChoiceState(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_ip;
    s32 var_lr;
    s32 var_r4;
    void *var_r1;
    void *var_r1_2;

    var_ip = 0;
    var_lr = 0;
    var_r4 = 0;
    if (arg1 != 0) {
        if (arg3 != 0) {
            var_r1 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0x98;
        } else {
            var_r1 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0xC;
        }
        temp_r1 = M2C_FIELD(var_r1, s32 *, 4);
        switch (temp_r1) {
        case 3:
            var_ip = 1;
            break;
        case 0:
        case 4:
            var_r4 = 1;
            break;
        }
    } else {
        var_ip = 1;
    }
    if (arg2 != 0) {
        if (arg3 != 0) {
            var_r1_2 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0xE4;
        } else {
            var_r1_2 = M2C_FIELD(arg0, s32 *, 0x28E7C) + 0x58;
        }
        temp_r1_2 = M2C_FIELD(var_r1_2, s32 *, 4);
        switch (temp_r1_2) {
        case 3:
            var_lr = 1;
            break;
        case 0:
        case 4:
            var_r4 = 1;
            break;
        }
    } else {
        var_lr = 1;
    }
    if (var_r4 != 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
    }
    if ((var_ip != 0) && (var_lr != 0)) {
        return 1;
    }
    return 0;
}

