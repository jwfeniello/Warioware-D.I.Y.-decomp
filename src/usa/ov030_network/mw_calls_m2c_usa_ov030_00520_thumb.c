/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aosslink_alarmCallback ov030_02225144_usa_m2c
#define aosslink_aoss_apc_callback ov030_02225130_usa_m2c
#define AOSSi_Sleep ov030_02225634_usa_m2c
#define APC_Disconnect ov030_02225ae0_usa_m2c
#define APC_End ov030_02225b18_usa_m2c
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
#define OS_SendMessage target_0209397c
#define SOC_Close target_0207a810
#define OS_Sleep target_020936b0
#define apc_APCi_MoveIdleState target_02225909
#define WCM_StartupAsync target_02084c60
#define WCM_CleanupAsync target_02084e64
#define WCM_DisconnectAsync target_02085394
#define apc_APCi_Notify target_02225651
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0207a5f4();
 SOC_Close();
 OS_Sleep();
 OS_SendMessage();
 DisableIrq();
 SetIrqDisableBit();
extern M2C_UNK target_02253fa0;
extern M2C_UNK target_022540e0;
extern s32 apc_APCi_MoveIdleState();
s32 target_02084af0();
s32 WCM_StartupAsync();
s32 WCM_CleanupAsync();
s32 WCM_DisconnectAsync();
void apc_APCi_Notify();

void ov030_02224f50_usa_m2c(void) {
    SOC_Close();
}

void aosslink_alarmCallback(s32 arg0) {
    OS_SendMessage(&target_02253fa0, arg0, 0);
}

void aosslink_aoss_apc_callback(s32 arg0) {
    OS_SendMessage(&target_02253fa0, arg0, 0);
}

s32 ov030_02224fd8_usa_m2c(s8 *arg0) {
    s32 var_r2;

    var_r2 = 0;
    if (*arg0 != 0) {
        do {
            var_r2 += 1;
        } while (*(arg0 + var_r2) != 0);
    }
    return var_r2;
}

void ov030_02224f3c_usa_m2c(void) {
    target_0207a5f4();
}

s32 ov030_02225bf4_usa_m2c(void (*arg0)(s32), s32 arg1, s32 arg2) {
    s32 sp0;
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r6_2;

    sp0 = arg2;
    temp_r4 = DisableIrq();
    temp_r0 = (arg1 + 0x53) & ~3;
    M2C_FIELD(&target_022540e0, s32 *, 0x24) = arg1;
    M2C_FIELD(&target_022540e0, s32 *, 8) = temp_r0;
    temp_r6 = (temp_r0 + 0x2F) & ~0x1F;
    M2C_FIELD(&target_022540e0, s32 *, 0) = temp_r6;
    temp_r6_2 = (temp_r6 + 0x231F) & ~0x1F;
    M2C_FIELD(&target_022540e0, s32 *, 0x20) = temp_r6_2;
    M2C_FIELD(temp_r0, s32 *, 4) = (s32) ((temp_r6_2 + 0xDF) & ~0x1F);
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 8) = (s32) ((arg1 + sp0) - M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 4));
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 0xC) = 0;
    M2C_FIELD(M2C_FIELD(&target_022540e0, s32 *, 8), s32 *, 0) = 3;
    M2C_FIELD(&target_022540e0, void (**)(s32), 0x1C) = arg0;
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 0) {
        if (target_02084af0(M2C_FIELD(&target_022540e0, s32 *, 0), 0x2300) != 0) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 1;
        goto block_4;
    }
block_4:
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 1) {
        if (WCM_StartupAsync(M2C_FIELD(&target_022540e0, s32 *, 8), apc_APCi_Notify) != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

void AOSSi_Sleep(void) {
    OS_Sleep();
}

s32 APC_Disconnect(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if ((M2C_FIELD(&target_022540e0, s32 *, 0x18) == 7) && (WCM_DisconnectAsync() == 3)) {
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 4;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

s32 APC_End(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if (M2C_FIELD(&target_022540e0, s32 *, 0x18) == 3) {
        if (WCM_CleanupAsync() != 3) {
            SetIrqDisableBit(temp_r4);
            return 0;
        }
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    if (apc_APCi_MoveIdleState() == 1) {
        M2C_FIELD(&target_022540e0, s32 *, 0x18) = 2;
        SetIrqDisableBit(temp_r4);
        return 1;
    }
    SetIrqDisableBit(temp_r4);
    return 0;
}

