/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UtilAcWcm_Start ov030_02226260_usa_m2c
#define atermset_DisconnectAP ov030_0222663c_usa_m2c
#define UtilAcWcm_Connect ov030_022261dc_usa_m2c
#define atermset_GetAdapterMac ov030_02226f60_usa_m2c
#define UtilAcWcm_Cleanup ov030_02226184_usa_m2c
#define APC_GetState ov030_0222631c_usa_m2c
#define UtilAcWcm_Disconnect ov030_0222614c_usa_m2c
#define UtilAc_OnAlarm ov030_02226410_usa_m2c
#define AtermApc_callback ov030_022263e0_usa_m2c
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define AtermApc_GetEvent target_022263a9
#define atermset_APCi_MoveIdleState target_02225fb9
#define SOC_Cleanup target_0207ac30
#define OS_Sleep target_020936b0
#define OS_GetMacAddress target_02094c8c
#define Copy32 target_02095540
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
#define atermset_APCi_Notify target_02225cad
#define WCM_StartupAsync target_02084c60
#define WCM_CleanupAsync target_02084e64
#define WCM_ConnectAsync target_02085190
#define WCM_DisconnectAsync target_02085394
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SOC_Cleanup();
 OS_Sleep();
 DisableIrq();
 SetIrqDisableBit();
 OS_GetMacAddress();
 Copy32();
 MI_CpuFill8();
 MemCopyAsm();
 target_022263e1();
extern M2C_UNK atermset_APCi_Notify;
extern s32 target_0222614d();
extern s32 AtermApc_GetEvent();
extern s32 target_022541b4;
extern s8 target_02254130;
extern void (*target_022541b0)(s32, s32);
s32 target_02084af0();
s32 WCM_StartupAsync();
s32 WCM_CleanupAsync();
s32 WCM_ConnectAsync();
s32 WCM_DisconnectAsync();
s32 atermset_APCi_MoveIdleState();

s32 UtilAcWcm_Start(void (*arg0)(s32, s32), s32 arg1, s32 arg2) {
    s32 sp0;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r6_2;

    sp0 = arg2;
    temp_r4 = DisableIrq();
    temp_r0 = (arg1 + 0x63) & ~3;
    M2C_FIELD(&target_02254130, s32 *, 0x28) = arg1;
    M2C_FIELD(&target_02254130, s32 *, 8) = temp_r0;
    temp_r6 = (temp_r0 + 0x2F) & ~0x1F;
    M2C_FIELD(&target_02254130, s32 *, 0x3C) = temp_r6;
    temp_r6_2 = (temp_r6 + 0x231F) & ~0x1F;
    M2C_FIELD(&target_02254130, s32 *, 0x4C) = temp_r6_2;
    M2C_FIELD(temp_r0, s32 *, 4) = (s32) ((temp_r6_2 + 0xDF) & ~0x1F);
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 8) = (s32) ((arg1 + sp0) - M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 4));
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 0xC) = 0;
    M2C_FIELD(M2C_FIELD(&target_02254130, s32 *, 8), s32 *, 0) = 3;
    target_022541b0 = arg0;
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 0) {
        if (target_02084af0(M2C_FIELD(&target_02254130, s32 *, 0x3C), 0x2300) != 0) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 1;
        goto block_4;
    }
block_4:
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 1) {
        if (WCM_StartupAsync(M2C_FIELD(&target_02254130, s32 *, 8), &atermset_APCi_Notify) != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

void atermset_DisconnectAP(void) {
    s32 var_r0;
    s32 var_r5;

    var_r5 = 1;
    if (M2C_FIELD(&target_02254130, s32 *, 0x20) != 0) {
        if (target_0222614d() != 0) {
            do {
                OS_Sleep(0xA);
                var_r0 = AtermApc_GetEvent();
                if (var_r0 != 0) {
                    do {
                        switch (var_r0) {
                        case 4:
                        case 5:
                            break;
                        case 14:
                            var_r5 = 0;
                            break;
                        default:
                            var_r5 = 0;
                            break;
                        }
                        var_r0 = AtermApc_GetEvent();
                    } while (var_r0 != 0);
                }
            } while (var_r5 != 0);
        }
        M2C_FIELD(&target_02254130, s32 *, 0x20) = 0;
    }
    if (M2C_FIELD(&target_02254130, s32 *, 0x24) != 0) {
        M2C_FIELD(&target_02254130, s32 *, 0x24) = 0;
        SOC_Cleanup();
    }
}

s32 UtilAcWcm_Connect(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    M2C_FIELD(&target_02254130, s32 *, 0x58) = arg2;
    if (arg1 != 0) {
        MemCopyAsm(arg1, M2C_FIELD(&target_02254130, u8 **, 0x28), 0x60);
    } else {
        MI_CpuFill8(M2C_FIELD(&target_02254130, u8 **, 0x28), 0, 0x60);
    }
    Copy32(arg0, M2C_FIELD(&target_02254130, s32 *, 0x4C), 0xC0);
    if (atermset_APCi_MoveIdleState() == 1) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 8;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    if ((M2C_FIELD(&target_02254130, s32 *, 0x2C) == 3) && (WCM_ConnectAsync(M2C_FIELD(&target_02254130, s32 *, 0x4C), M2C_FIELD(&target_02254130, u8 **, 0x28), M2C_FIELD(&target_02254130, s32 *, 0x58)) == 3)) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 8;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

s32 atermset_GetAdapterMac(void) {
    OS_GetMacAddress();
    return 1;
}

s32 UtilAcWcm_Cleanup(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if (M2C_FIELD(&target_02254130, s32 *, 0x2C) == 3) {
        if (WCM_CleanupAsync() != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    if (atermset_APCi_MoveIdleState() == 1) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

s32 APC_GetState(void) {
    return M2C_FIELD(&target_02254130, s32 *, 0x2C);
}

s32 UtilAcWcm_Disconnect(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if ((M2C_FIELD(&target_02254130, s32 *, 0x2C) == 7) && (WCM_DisconnectAsync() == 3)) {
        M2C_FIELD(&target_02254130, s32 *, 0x2C) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

void UtilAc_OnAlarm(s32 arg0) {
    target_022263e1(arg0, 0);
}

void AtermApc_callback(s32 arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(&target_02254130, s32 *, 0x68) + 1;
    if ((temp_r4 != M2C_FIELD(&target_02254130, s32 *, 0x6C)) && (M2C_FIELD(&target_02254130, s32 *, 0x68) != (M2C_FIELD(&target_02254130, s32 *, 0x6C) + 3))) {
        (&target_022541b4)[M2C_FIELD(&target_02254130, s32 *, 0x68)] = arg0;
        M2C_FIELD(&target_02254130, s32 *, 0x68) = temp_r4;
        if (temp_r4 >= 4) {
            M2C_FIELD(&target_02254130, s32 *, 0x68) = 0;
        }
    }
}

