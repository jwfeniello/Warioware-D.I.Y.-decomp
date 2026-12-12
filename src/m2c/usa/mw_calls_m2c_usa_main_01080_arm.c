/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartConnectionStage main_020248b0_usa_m2c
#define UpdateLocalEntryState main_02024728_usa_m2c
#define IsWorkerEntryFlagSet main_02024ba8_usa_m2c
#define ResetWorkerEntry main_02024eac_usa_m2c
#define IsConnectionReady main_020250c4_usa_m2c
#define ClearTransferFlagsBoth main_02025094_usa_m2c
#define SetFlagFC1Guarded main_02025108_usa_m2c
#define IsWorkerResultReady main_02025184_usa_m2c
#define CheckConnectionOrSetError main_020251ac_usa_m2c
#define BeginPendingOperation main_02025620_usa_m2c
#define ClearFlagFc1AndCheckFc5 main_0202511c_usa_m2c
#define SetOperationBusyFlag main_020256ac_usa_m2c
#define SetFlagFEAGuarded main_02025838_usa_m2c
#define ClearPendingOperationFlag main_020256e0_usa_m2c
#define ClearPendingOperationFlag_02025678 main_02025678_usa_m2c
#define ClearFlagFeaAndCheckFee main_0202584c_usa_m2c
#define MemClearWrapper target_02020b8c
#define StartLocalConnectionStage target_02024800
#define RefreshLocalEntry target_02024900
#define GetNetworkStatusFlags target_020249b4
#define IsTransferReadyToSend target_02025148
#define ResetConnectionEntryState target_02024770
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


 MemClearWrapper();
 StartLocalConnectionStage();
 target_020248b0();
 RefreshLocalEntry();
 target_02218fcc();
 target_022455bc();
extern s32 GetNetworkStatusFlags();
extern s32 IsTransferReadyToSend();
s32 ResetConnectionEntryState();
s32 target_0202511c();
s32 target_0202584c();
s32 target_02216b88();
s32 target_02216c60();

void StartConnectionStage(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        MemClearWrapper(0x176A);
    }
    if (M2C_FIELD(arg0, s32 *, 0x78) == 0) {
        MemClearWrapper(0x176B);
    }
    target_022455bc(M2C_FIELD(arg0, s32 *, 0x78));
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 3) = 1;
}

void UpdateLocalEntryState(void *arg0) {
    s32 temp_r0;

    temp_r0 = ResetConnectionEntryState();
    if (!(temp_r0 & 1)) {
        StartLocalConnectionStage(arg0);
    } else if ((M2C_FIELD(arg0, u8 *, 2) != 0) || !(temp_r0 & 0x8000)) {
        target_020248b0(arg0);
    }
    RefreshLocalEntry(arg0);
}

s32 IsWorkerEntryFlagSet(void *arg0, u32 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0x7C) == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        MemClearWrapper(0x186D);
    }
    if (GetNetworkStatusFlags((arg1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x7C)) & 1) {
        return 1;
    }
    return 0;
}

void ResetWorkerEntry(u8 *arg0, u32 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0x7C) == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        MemClearWrapper(0x1917);
    }
    target_02218fcc((arg1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x7C));
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 3) = 1;
}

s32 IsConnectionReady(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0xFC5) == 0) || (M2C_FIELD(arg0, u8 *, 0xFC1) != 0)) {
        return 0;
    }
    if ((M2C_FIELD(arg0, u8 *, 0xFEE) != 0) && (M2C_FIELD(arg0, u8 *, 0xFEA) == 0)) {
        return 1;
    }
    return 0;
}

s32 ClearTransferFlagsBoth(void *arg0) {
    s32 var_r4;

    var_r4 = 1;
    if (target_0202511c() == 0) {
        var_r4 = 0;
    }
    if (target_0202584c(arg0) == 0) {
        var_r4 = 0;
    }
    return var_r4;
}

void SetFlagFC1Guarded(void *arg0, s8 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0xF84) != 0) && (arg1 != 0)) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xFC1) = arg1;
}

s32 IsWorkerResultReady(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFDD) == 0) {
        return 0;
    }
    if (target_02216c60() != 0) {
        return 1;
    }
    return 0;
}

void CheckConnectionOrSetError(void *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    if (IsTransferReadyToSend() == 0) {
        M2C_FIELD(arg0, s8 *, 0xFC7) = 1;
        return;
    }
    if (target_02216b88(arg1, arg2, arg3) == 0) {
        M2C_FIELD(arg0, s8 *, 0xFC7) = 1;
    }
}

void BeginPendingOperation(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFDD) != 0) {
        MemClearWrapper(0x1B97);
    }
    if (M2C_FIELD(arg0, u8 *, 0xFC7) != 0) {
        MemClearWrapper(0x1B98);
    }
    M2C_FIELD(arg0, u8 *, 0xFDD) = 1U;
    M2C_FIELD(arg0, s8 *, 0xFDE) = 0;
    M2C_FIELD(arg0, s32 *, 0xFE0) = 4;
    M2C_FIELD(arg0, s32 *, 0xFE4) = 0;
}

s32 ClearFlagFc1AndCheckFc5(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xFC1) = 0U;
    if ((M2C_FIELD(arg0, u8 *, 0xFC5) != 0) && (M2C_FIELD(arg0, u8 *, 0xFC1) == 0)) {
        return 1;
    }
    return 0;
}

void SetOperationBusyFlag(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFE8) != 0) {
        MemClearWrapper(0x1BB0);
    }
    M2C_FIELD(arg0, u8 *, 0xFE8) = 1U;
    M2C_FIELD(arg0, s8 *, 0xFE9) = 0;
}

void SetFlagFEAGuarded(void *arg0, s8 arg1) {
    if ((M2C_FIELD(arg0, s32 *, 0xF84) != 0) && (arg1 != 0)) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xFEA) = arg1;
}

void ClearPendingOperationFlag(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFE8) == 0) {
        MemClearWrapper(0x1BBB);
    }
    M2C_FIELD(arg0, u8 *, 0xFE8) = 0U;
}

void ClearPendingOperationFlag_02025678(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0xFDD) == 0) {
        MemClearWrapper(0x1BA5);
    }
    M2C_FIELD(arg0, u8 *, 0xFDD) = 0U;
    M2C_FIELD(arg0, s8 *, 0xFC7) = 1;
}

s32 ClearFlagFeaAndCheckFee(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xFEA) = 0U;
    if ((M2C_FIELD(arg0, u8 *, 0xFEE) != 0) && (M2C_FIELD(arg0, u8 *, 0xFEA) == 0)) {
        return 1;
    }
    return 0;
}

