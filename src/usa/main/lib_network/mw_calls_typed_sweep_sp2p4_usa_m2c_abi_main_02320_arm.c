
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 main_02056e2c_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, void *arg1, s8 *arg2, s32 arg3) {
    if (arg0 == 0) {
        return 0;
    }
    if (arg1 == NULL) {
        return 0;
    }
    if (arg2 == NULL) {
        return 0;
    }
    if (arg3 <= 0) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 0) = arg0;
    M2C_FIELD(arg1, s8 **, 4) = arg2;
    M2C_FIELD(arg1, s32 *, 8) = arg3;
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, s32 *, 0x10) = 0;
    M2C_FIELD(arg1, s32 *, 0x14) = 0;
    M2C_FIELD(arg1, s32 *, 0x18) = 1;
    M2C_FIELD(arg1, s32 *, 0x1C) = 1;
    M2C_FIELD(arg1, s32 *, 0x20) = 0;
    *M2C_FIELD(arg1, s8 **, 4) = 0;
    return 1;
}

s32 main_02056e8c_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    if (arg0 == 0) {
        return 0;
    }
    if (arg1 == NULL) {
        return 0;
    }
    if (arg2 == 0) {
        return 0;
    }
    if (arg3 <= 0) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 0) = arg0;
    M2C_FIELD(arg1, s32 *, 4) = arg2;
    M2C_FIELD(arg1, s32 *, 8) = arg3;
    M2C_FIELD(arg1, s32 *, 0x10) = 0;
    M2C_FIELD(arg1, s32 *, 0x14) = 0;
    M2C_FIELD(arg1, s32 *, 0x18) = 1;
    M2C_FIELD(arg1, s32 *, 0x1C) = 1;
    M2C_FIELD(arg1, s32 *, 0x20) = 1;
    M2C_FIELD(arg1, s32 *, 0xC) = arg3;
    return 1;
}

void main_02057464_usa_m2c_abi_sweep_sp2p4_natural(void *arg0) {
    s32 (*temp_ip)(s32, s32, s32, s32, s32);
    s32 temp_r0;
    s32 var_r4;

    temp_ip = M2C_FIELD(arg0, s32 (**)(s32, s32, s32, s32, s32), 0x44);
    if (temp_ip == NULL) {
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        var_r4 = M2C_FIELD(arg0, s32 *, 0xE8);
    } else {
        var_r4 = 0;
    }
    temp_r0 = temp_ip(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 0x3C), var_r4, M2C_FIELD(arg0, s32 *, 0x124), M2C_FIELD(arg0, s32 *, 0x48));
    if (var_r4 == 0) {
        return;
    }
    if (temp_r0 == 0) {
        M2C_FIELD(arg0, s32 *, 0x100) = 1;
    }
}

void main_020574bc_usa_m2c_abi_sweep_sp2p4_natural(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    M2C_UNK (*temp_ip)(s32, s32, M2C_UNK, M2C_UNK, s32, s32, s32);

    temp_ip = M2C_FIELD(arg0, M2C_UNK (**)(s32, s32, M2C_UNK, M2C_UNK, s32, s32, s32), 0x40);
    if (temp_ip == NULL) {
        return;
    }
    temp_ip(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 0x10), arg1, arg2, M2C_FIELD(arg0, s32 *, 0x124), M2C_FIELD(arg0, s32 *, 0x128), M2C_FIELD(arg0, s32 *, 0x48));
}

