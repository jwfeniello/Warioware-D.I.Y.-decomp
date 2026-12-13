/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasPendingConnectionWork main_020223b4_usa_m2c
#define CopyToWorkerBuffer main_02021dd0_usa_m2c
#define LookupAndFinalize main_020221b8_usa_m2c
#define ProcessTransferStateUpdate main_02022258_usa_m2c
#define AdvanceNetworkStateMachine main_02022d3c_usa_m2c
#define SetUniqueEntryAndFinalize main_0202220c_usa_m2c
#define FindOrInsertSaveRecordEntry main_02022154_usa_m2c
#define CopyTransferHeader main_02021df4_usa_m2c
#define RequestSessionStart main_02022db8_usa_m2c
#define CheckWorkerReleased main_02022cec_usa_m2c
#define IsStatusBit0Set main_02021e24_usa_m2c
#define HasPendingNetworkFlags main_020222e8_usa_m2c
#define TransferAssertFailed target_02020b8c
#define CompareSaveRecordEntries target_02024fd8
#define QueueStateTransitionIfIdle target_02022ec4
#define MemCopyAsm target_020956d8
#define IsTransferIdleState target_02022f04
#define ValidateAndQueueStateTransition target_02022e68
#define QueueStateTransition target_02023130
#define ResetWorkerEntry target_02024eac
#define GetNetworkStatusFlags target_020249b4
#define AddFriend target_02024bf8
#define SetFriendFromKey target_02024d68
#define SetFriendAt target_02024db4
#define ClearTransferFlagsBoth target_02025094
#define IsAtTargetLevel target_02022e04
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TransferAssertFailed();
 ValidateAndQueueStateTransition();
 QueueStateTransitionIfIdle();
 QueueStateTransition();
 ResetWorkerEntry();
 CompareSaveRecordEntries();
 MemCopyAsm();
s32 GetNetworkStatusFlags();
s32 AddFriend();
s32 SetFriendFromKey();
s32 SetFriendAt();
s32 ClearTransferFlagsBoth();
s8 IsTransferIdleState();
u8 IsAtTargetLevel();

u8 HasPendingConnectionWork(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x317C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x317E) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, s32 *, 0x3180) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31F6);
}

void CopyToWorkerBuffer(void *arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x31C0);
    if ((temp_r0 != 0) && (arg1 != 0)) {
        MemCopyAsm(temp_r0, arg1, 0x40);
    }
}

s32 LookupAndFinalize(s32 *arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        TransferAssertFailed(0x8A7);
    }
    temp_r4 = SetFriendFromKey(arg0, arg1, arg2, arg3);
    CompareSaveRecordEntries(arg0);
    return temp_r4;
}

void ProcessTransferStateUpdate(s32 *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        TransferAssertFailed(0x8C5);
    }
    ResetWorkerEntry(arg0, arg1);
    CompareSaveRecordEntries(arg0);
}

void AdvanceNetworkStateMachine(s32 *arg0) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        TransferAssertFailed(0xC1C);
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x14);
    switch (temp_r0) {
    case 0:
        ValidateAndQueueStateTransition(arg0);
        return;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0) == 0) {
            TransferAssertFailed(0xC89);
        }
        QueueStateTransition(arg0, 2);
        return;
    default:
        TransferAssertFailed(0xC24);
        return;
    }
}

s32 SetUniqueEntryAndFinalize(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        TransferAssertFailed(0x8AF);
    }
    temp_r4 = SetFriendAt(arg0, arg1, arg2);
    CompareSaveRecordEntries(arg0);
    return temp_r4;
}

s32 FindOrInsertSaveRecordEntry(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, u8 arg4) {
    s32 temp_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        TransferAssertFailed(0x87F);
    }
    temp_r4 = AddFriend(arg0, arg1, arg2, arg3, (s32) arg4);
    CompareSaveRecordEntries(arg0);
    return temp_r4;
}

s32 CopyTransferHeader(void *arg0, s32 arg1) {
    s32 temp_r0;

    if (M2C_FIELD(arg0, u8 *, 0xA4) != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x98);
        if ((temp_r0 != 0) && (arg1 != 0)) {
            MemCopyAsm(temp_r0, arg1, 0xC);
            return 1;
        }
    }
    return 0;
}

void RequestSessionStart(s32 *arg0, u8 arg1) {
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        TransferAssertFailed(0xC2C);
    }
    if (IsAtTargetLevel(arg0) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xF6C) = 1;
    M2C_FIELD(arg0, u8 *, 0xF6D) = arg1;
    QueueStateTransitionIfIdle(arg0);
}

s32 CheckWorkerReleased(s32 *arg0) {
    s32 var_r4;

    if (IsTransferIdleState() == 0) {
        M2C_FIELD(arg0, s8 *, 0xF64) = 1;
        QueueStateTransitionIfIdle(arg0);
    }
    var_r4 = 1;
    if (IsTransferIdleState(arg0) == 0) {
        var_r4 = 0;
    }
    if (ClearTransferFlagsBoth(arg0) == 0) {
        var_r4 = 0;
    }
    return var_r4;
}

s32 IsStatusBit0Set(void) {
    if (GetNetworkStatusFlags() & 1) {
        return 1;
    }
    return 0;
}

u8 HasPendingNetworkFlags(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x3149) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314B) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x314D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315C) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x315D) != 0) {
        return 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x316C) != 0) {
        return 1U;
    }
    return M2C_FIELD(arg0, u8 *, 0x31E6);
}

