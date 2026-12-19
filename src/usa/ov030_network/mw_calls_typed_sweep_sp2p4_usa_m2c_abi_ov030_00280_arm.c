/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetGPStatus ov030_022197a0_usa_m2c_abi_sweep_sp2p4_natural
#define DWCi_GetUserData target_02218530
#define DWCi_CheckLogin target_02218df8
#define gpDeleteBuddy target_0205ddc8
#define MI_CpuFill8 target_0209561c
#define gpIsBuddy target_0205dd50
#define gpSetStatusA target_0205de24
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK gpDeleteBuddy();
M2C_UNK MI_CpuFill8();
extern M2C_UNK target_02252a08;
extern s32 DWCi_GetUserData();
extern s32 DWCi_CheckLogin();
s32 gpIsBuddy();
s32 gpSetStatusA();
s32 DWC_GetGsProfileId();

s32 ov030_02218f98_usa_m2c_abi_sweep_sp2p4_natural(void) {
    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && ((u32) (u8) (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1E) + 0xFF) <= 1U)) {
        return 0;
    }
    return 1;
}

void ov030_02218fcc_usa_m2c_abi_sweep_sp2p4_natural(M2C_UNK *arg0) {
    s32 temp_r0;

    if ((M2C_FIELD(&target_02252a08, void **, 0xC) != NULL) && (DWCi_CheckLogin() != 0) && (DWCi_GetUserData() != 0)) {
        temp_r0 = DWC_GetGsProfileId(DWCi_GetUserData(), arg0);
        if ((temp_r0 != 0) && (temp_r0 != -1)) {
            if (gpIsBuddy(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), temp_r0) != 0) {
                gpDeleteBuddy(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), temp_r0);
            }
        }
    }
    MI_CpuFill8(arg0, 0, 0xC);
}

s32 ov030_02219060_usa_m2c_abi_sweep_sp2p4_natural(s32 arg0, s32 arg1) {
    if (M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) {
        return 0;
    }
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x44) = arg0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x48) = arg1;
    return 1;
}

s32 DWCi_SetGPStatus(s32 arg0, M2C_UNK *arg1, s32 arg2) {
    M2C_UNK *var_r5;
    s32 var_r4;
    s32 var_r6;

    var_r6 = arg0;
    var_r5 = arg1;
    var_r4 = arg2;
    if ((M2C_FIELD(&target_02252a08, void **, 0xC) == NULL) || (DWCi_CheckLogin() == 0)) {
        return 0;
    }
    if (var_r6 == -1) {
        var_r6 = M2C_FIELD(*M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4), s32 *, 0x23C);
    }
    if (var_r5 == NULL) {
        var_r5 = *M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4) + 0x3B8;
    }
    if (var_r4 == 0) {
        var_r4 = *M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4) + 0x4B8;
    }
    return gpSetStatusA(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), void ***, 4), var_r6, var_r5, var_r4);
}

