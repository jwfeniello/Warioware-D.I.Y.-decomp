/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWirelessAndCheck main_020a4d0c_usa_m2c
#define SetGlobalField26 main_020a4fac_usa_m2c
#define CallStartWirelessAndCheck main_020a4d44_usa_m2c
#define GetContextField8 main_020a50e8_usa_m2c
#define GetWirelessStatusBitmask main_020a5110_usa_m2c
#define IsValidBufferConfig main_020a4928_usa_m2c
#define Clear70Bytes main_020a51c8_usa_m2c
#define SendWirelessSetupCommands main_020a3554_usa_m2c
#define GetContextFieldC main_020a50fc_usa_m2c
#define IsNetStateFlagSet main_020a5170_usa_m2c
#define IsWirelessSessionReady main_020a34f4_usa_m2c
#define HaltIfNotInitializedLocked main_020a4de4_usa_m2c
#define ResetWirelessState main_020a2eb4_usa_m2c
#define StartWirelessSetup main_020a4a30_usa_m2c
#define SetWirelessStateTo5 main_020a31e8_usa_m2c
#define SetTouchCallbackLocked target_0209e740
#define SetIrqDisableBit target_02094b80
#define HaltForever target_02094ec0
#define MemFill32_0209561c target_0209561c
#define ClearGlobalFlags5 target_020a2ee0
#define WirelessStartWithCallback target_0209f018
#define SendWirelessCommand29 target_020a0a2c
#define DisableIrq target_02094b6c
#define CallWithZeroFlag3 target_0209ef90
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


 SetIrqDisableBit();
 HaltForever();
 MemFill32_0209561c();
 SetTouchCallbackLocked();
 ClearGlobalFlags5();
 target_020a3554();
 target_020a4d0c();
 target_020a4d50();
 target_020a4fac();
 target_020a5190();
extern M2C_UNK target_020c7ffc;
extern M2C_UNK target_021d7b80;
extern M2C_UNK target_021dd620;
s16 WirelessStartWithCallback();
s16 SendWirelessCommand29();
s32 DisableIrq();
s32 CallWithZeroFlag3();
void target_020a35e8();

s16 StartWirelessAndCheck(void) {
    s16 var_r4;

    var_r4 = WirelessStartWithCallback(M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s32 *, 0x508));
    target_020a5190(1, var_r4);
    if (var_r4 == 2) {
        var_r4 = 0;
    }
    return var_r4;
}

void SetGlobalField26(s16 arg0) {
    M2C_FIELD(&target_021dd620, s16 *, 0x26) = arg0;
}

void CallStartWirelessAndCheck(void) {
    target_020a4d0c();
}

s32 GetContextField8(void) {
    return M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s32 *, 8);
}

u8 GetWirelessStatusBitmask(void) {
    s32 var_ip;
    s32 var_r1;
    s32 var_r2;
    s32 var_r3;

    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x12) != 0) {
        var_r2 = 2;
    } else {
        var_r2 = 0;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0xE) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 0;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x14) != 0) {
        var_ip = 4;
    } else {
        var_ip = 0;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x16) != 0) {
        var_r1 = 8;
    } else {
        var_r1 = 0;
    }
    return (u8) (var_r1 | (var_ip | (var_r3 | var_r2)));
}

s32 IsValidBufferConfig(u32 arg0, u32 arg1, s16 arg2) {
    if ((arg0 > 0x1FEU) || (arg0 < 0xE4U)) {
        return 0;
    }
    if ((arg1 > 0x10U) || (arg1 < 8U)) {
        return 0;
    }
    if ((s32) ((arg2 * (((arg1 + 0x20) * 4) + 0x70)) + (((arg0 + 0x26) * 4) + 0x14A)) < 0x15E0) {
        return 1;
    }
    return 0;
}

void Clear70Bytes(void *arg0) {
    MemFill32_0209561c(arg0, 0, 0x70);
}

void SendWirelessSetupCommands(void) {
    target_020a5190(0x80, SetTouchCallbackLocked(target_020a35e8));
    target_020a5190(0x1D, SendWirelessCommand29(target_020a35e8, M2C_FIELD(&target_020c7ffc, u16 *, 6), M2C_FIELD(&target_020c7ffc, u16 *, 2), M2C_FIELD(&target_020c7ffc, u16 *, 0), (s32) M2C_FIELD(&target_020c7ffc, u16 *, 4)));
}

s32 GetContextFieldC(void) {
    return (s32) M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0xC);
}

s32 IsNetStateFlagSet(void) {
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u8 *, 0x50D) == 1) {
        return 1;
    }
    return 0;
}

s32 IsWirelessSessionReady(void) {
    s32 var_r0;
    s32 var_r2;
    s32 var_r3;

    var_r0 = 0;
    var_r3 = 0;
    var_r2 = 0;
    if ((M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x528) == 1) && (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u8 *, 0x50C) == 0)) {
        var_r3 = 1;
    }
    if ((var_r3 != 0) && (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x526) == 0)) {
        var_r2 = 1;
    }
    if ((var_r2 != 0) && (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), u16 *, 0x52A) != 0)) {
        var_r0 = 1;
    }
    return var_r0;
}

void HaltIfNotInitializedLocked(void) {
    s32 temp_r4;

    temp_r4 = DisableIrq();
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 0xC), s32 *, 0x1320) == 0) {
        HaltForever();
    }
    target_020a4d50();
    SetIrqDisableBit(temp_r4);
}

void ResetWirelessState(void) {
    M2C_FIELD(&target_021d7b80, s32 *, 0x18) = 0;
    M2C_FIELD(&target_021d7b80, s32 *, 0x1C) = 0;
    M2C_FIELD(&target_021d7b80, s8 *, 0x24) = 1;
    M2C_FIELD(&target_021d7b80, s32 *, 0x14) = 0;
    ClearGlobalFlags5();
}

s32 StartWirelessSetup(void) {
    s32 temp_r0;

    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x528) = 0;
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x52A) = 0;
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x526) = 0;
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s16 *, 0x548) = 0;
    target_020a4fac(0xA);
    if (M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 0xC), s32 *, 0x1320) == 0) {
        do {
            temp_r0 = CallWithZeroFlag3(M2C_FIELD(&target_021dd620, s32 *, 4), M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), void (**)(void *), 0x508), M2C_FIELD(&target_021dd620, u16 *, 0));
        } while (temp_r0 == 4);
        if (temp_r0 != 2) {
            return 8;
        }
        SetTouchCallbackLocked(M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), void (**)(void *), 0x508));
        M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s8 *, 0x50D) = 1;
        return 0;
    }
    SetTouchCallbackLocked(M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), void (**)(void *), 0x508));
    M2C_FIELD(M2C_FIELD(&target_021dd620, void **, 8), s8 *, 0x50D) = 1;
    target_020a3554();
    return 0;
}

void SetWirelessStateTo5(void) {
    M2C_FIELD(M2C_FIELD(&target_021d7b80, void **, 0x1C), s16 *, 0x4B0) = 1;
    M2C_FIELD(&target_021d7b80, u8 *, 0x26) = (u8) M2C_FIELD(M2C_FIELD(&target_021d7b80, void **, 0x1C), u8 *, 0x4B4);
    M2C_FIELD(&target_021d7b80, s8 *, 0x24) = 5;
}

