/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeSOCConfig ov030_0220eae8_usa_m2c_sweep_sp2p4_byte
#define DWCi_AC_GetMemPtr target_0220c9b8
#define ConvAddress target_0220eba8
#define FillWords_02095524 target_02095524
#define WCM_GetPhase target_020856c0
#define ConnectTestRetry target_0220eab8
#define WCM_EndSearchAsync target_020850ec
#define WCM_DisconnectAsync target_02085394
#define WCM_TerminateAsync target_020854b0
#define MemCopyAsm target_020956d8
#define RestartSearch target_0220e124
#define MakeSOCConfig_data_0224bc74 target_0224bc74
#define ConvNetMask target_0220ebfc
#define RecoveredRoutine_0220dbc0 target_0220dbc0
#define GetIPAddress target_0220e97c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 WCM_EndSearchAsync();
 WCM_DisconnectAsync();
 WCM_TerminateAsync();
 FillWords_02095524();
 MemCopyAsm();
 DWCi_AC_GetMemPtr();
 target_0220ca8c();
 RestartSearch();
 target_02212640();
 target_02212738();
extern M2C_UNK MakeSOCConfig_data_0224bc74;
s32 target_0220cb6c();
s32 ConvAddress();
s32 ConvNetMask();
s32 target_022127a0();
s32 target_022127e0();
u32 WCM_GetPhase();
u8 target_0220ca70();
u8 RecoveredRoutine_0220dbc0();
u8 target_0220dc20();
u8 target_0220de14();
u8 target_0220dea4();
u8 target_0220e918();
u8 GetIPAddress();
u8 target_0220ea0c();
u8 target_0220ea38();
u8 target_0220eaa4();
u8 ConnectTestRetry();

u8 ov030_0220dae0_usa_m2c_sweep_sp2p4_byte(s32 arg0) {
    void *temp_r4;

    temp_r4 = DWCi_AC_GetMemPtr(0x10);
    switch (arg0) {
    case 0:
        FillWords_02095524(0, ((void *)temp_r4) + 0x300, 0x144);
        M2C_FIELD(temp_r4, u8 *, 0xD10) = RecoveredRoutine_0220dbc0(temp_r4);
        break;
    case 1:
        M2C_FIELD(temp_r4, u8 *, 0xD10) = target_0220de14();
        M2C_FIELD(temp_r4, u8 *, 0xD0F) = target_0220dea4(temp_r4);
        break;
    case 2:
        FillWords_02095524(0, ((void *)temp_r4) + 0x300, 0x144);
        M2C_FIELD(temp_r4, u8 *, 0xD0F) = 0U;
        M2C_FIELD(temp_r4, u8 *, 0xD10) = target_0220dc20(temp_r4);
        break;
    }
    return M2C_FIELD(temp_r4, u8 *, 0xD10);
}

u8 ov030_0220dee8_usa_m2c_sweep_sp2p4_natural(void) {
    u32 temp_r0;
    u8 var_r5;
    void *temp_r4;

    temp_r4 = DWCi_AC_GetMemPtr(0x10);
    var_r5 = 9;
    temp_r0 = WCM_GetPhase();
    switch (temp_r0) {
    default:
        break;
    case 3:
        var_r5 = M2C_FIELD(temp_r4, u8 *, 0xD0E);
        if (((u32) (M2C_FIELD(temp_r4, u8 *, 0xD0C) << 0x18) >> 0x1E) == 1) {
            var_r5 = 7;
            M2C_FIELD((temp_r4 + (M2C_FIELD(temp_r4, u8 *, 0xD13) * 4)), s8 *, 0x444) = 0;
        } else if (((u32) var_r5 >= 3U) && ((u32) var_r5 <= 5U)) {
            RestartSearch(var_r5);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        target_0220ca8c(4);
        var_r5 = 0x11;
        break;
    case 11:
        target_0220ca8c(0);
        var_r5 = 0x11;
        break;
    }
    return var_r5;
}

u8 ov030_0220e81c_usa_m2c_sweep_sp2p4_natural(void) {
    u32 temp_r0;
    u8 var_r4;
    void *temp_r5;

    var_r4 = target_0220ca70();
    temp_r5 = DWCi_AC_GetMemPtr(0x10);
    if (WCM_GetPhase() == 9) {
        temp_r0 = var_r4 - 0xA;
        switch (temp_r0) {
        default:
            break;
        case 0:
            var_r4 = target_0220e918(temp_r5);
            break;
        case 2:
            var_r4 = GetIPAddress(temp_r5);
            break;
        case 3:
            var_r4 = target_0220ea0c();
            break;
        case 4:
            var_r4 = target_0220ea38(temp_r5);
            break;
        case 5:
            var_r4 = target_0220eaa4(temp_r5);
            break;
        case 1:
            var_r4 = ConnectTestRetry();
            break;
        }
    } else {
        switch (var_r4) {
        case 15:
            var_r4 = target_0220eaa4(temp_r5);
            break;
        case 11:
            var_r4 = ConnectTestRetry();
            break;
        case 14:
            target_02212738();
            target_02212640();
            
        default:
            var_r4 = 0xB;
            M2C_FIELD((temp_r5 + (M2C_FIELD(temp_r5, u8 *, 0xD13) * 4)), s8 *, 0x444) = 2;
            break;
        }
    }
    return var_r4;
}

u8 ov030_0220ea38_usa_m2c_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r0;
    void *temp_r4;

    temp_r4 = DWCi_AC_GetMemPtr(1);
    temp_r0 = target_022127a0();
    if (temp_r0 != 0) {
        if (M2C_FIELD(temp_r4, u8 *, 0x15) == target_0220cb6c(M2C_FIELD(arg0, u8 *, 0xD0D))) {
            M2C_FIELD(temp_r4, s32 *, 0x10) = target_022127e0();
        }
        target_02212640();
        if (temp_r0 == 0xB) {
            return 0xFU;
        }
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u8 *, 0xD13) * 4)), s8 *, 0x444) = 1;
        return 0xBU;
    }
    return 0xEU;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov030_usa_0_1_arm.c. */
void MakeSOCConfig(void *arg0, void *arg1, void *arg2) {
    void *temp_r5;

    MemCopyAsm(&MakeSOCConfig_data_0224bc74, arg2, 0x58);
    M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(arg2, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 4);
    if ((u32) M2C_FIELD(arg1, u8 *, 0xD0D) >= 6U) {
        return;
    }
    temp_r5 = arg1 + (target_0220cb6c() << 8);
    if (M2C_FIELD(temp_r5, u8 *, 0xC0) != 0) {
        M2C_FIELD(arg2, s32 *, 0xC) = 0;
        M2C_FIELD(arg2, s32 *, 0x10) = ConvAddress(((void *)temp_r5) + 0xC0);
        M2C_FIELD(arg2, s32 *, 0x14) = ConvNetMask(M2C_FIELD(temp_r5, u8 *, 0xD0));
        M2C_FIELD(arg2, s32 *, 0x18) = ConvAddress(((void *)temp_r5) + 0xC4);
        M2C_FIELD(arg2, s32 *, 0x1C) = ConvAddress(((void *)temp_r5) + 0xC8);
        M2C_FIELD(arg2, s32 *, 0x20) = ConvAddress(((void *)temp_r5) + 0xCC);
        return;
    }
    M2C_FIELD(arg2, s32 *, 0xC) = 1;
    M2C_FIELD(arg2, s32 *, 0x10) = 0;
    M2C_FIELD(arg2, s32 *, 0x14) = 0;
    M2C_FIELD(arg2, s32 *, 0x18) = 0;
    M2C_FIELD(arg2, s32 *, 0x1C) = 0;
    M2C_FIELD(arg2, s32 *, 0x20) = 0;
}

