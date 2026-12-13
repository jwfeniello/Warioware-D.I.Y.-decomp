/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StoreTransferResult main_02026090_usa_m2c_abi_sweep_sp2p4_natural
#define CopyBufferChecked main_020260d4_usa_m2c_abi_sweep_sp2p4_natural
#define AllocWorkerBufferAligned main_020261ac_usa_m2c_abi_sweep_sp2p4_natural
#define CallWorkerFreeCallback main_0202621c_usa_m2c_abi_sweep_sp2p4_natural
#define GetOrCreateTransferWorker main_02026318_usa_m2c_abi_sweep_sp2p4_natural
#define DestroyWorkerSingleton main_02026358_usa_m2c_abi_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
#define gTransferWorkerHolder target_021a2b38
#define OperatorDelete_02002878 target_02002878
#define Alloc target_02002840
#define ReleaseWorkerResources target_0202178c
#define MemCopyAsm target_020956d8
#define CreateTransferWorker target_020262ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK * Alloc();
M2C_UNK OperatorDelete_02002878();
M2C_UNK TransferAssertFailed();
M2C_UNK ReleaseWorkerResources();
M2C_UNK MemCopyAsm();
extern M2C_UNK *gTransferWorkerHolder;
extern s32 CreateTransferWorker();

void StoreTransferResult(s32 arg0, void **arg1, void *arg2) {
    if (arg2 == NULL) {
        TransferAssertFailed(0x1E4E);
    }
    if (arg0 != 1) {
        return;
    }
    M2C_FIELD(arg2, s32 *, 0x1030) = (s32) M2C_FIELD(*arg1, s32 *, 8);
    M2C_FIELD(arg2, s8 *, 0x1034) = 1;
}

void CopyBufferChecked(s32 arg0, s32 arg1, void *arg2) {
    if (arg2 == NULL) {
        TransferAssertFailed(0x1E64);
    }
    if (arg0 == 0) {
        return;
    }
    if (M2C_FIELD(arg2, s32 *, 0x103C) != arg1) {
        TransferAssertFailed(0x1E69);
    }
    MemCopyAsm(arg0, M2C_FIELD(arg2, s32 *, 0x1038), arg1);
}

s32 AllocWorkerBufferAligned(M2C_UNK *arg0, M2C_UNK arg1) {
    s32 (*temp_r1)(M2C_UNK);
    s32 var_r4;

    var_r4 = 0;
    if (M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8) == NULL) {
        TransferAssertFailed(0x2097);
    }
    temp_r1 = M2C_FIELD(arg0, s32 (**)(M2C_UNK), 8);
    if (temp_r1 != NULL) {
        var_r4 = temp_r1(arg1);
    }
    if (var_r4 == 0) {
        TransferAssertFailed(0x209B);
    }
    if (var_r4 & 0x1F) {
        TransferAssertFailed(0x209C);
    }
    return var_r4;
}

void CallWorkerFreeCallback(M2C_UNK *arg0, s32 arg1) {
    M2C_UNK (*temp_r1)(s32);

    if (M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC) == NULL) {
        TransferAssertFailed(0x20A7);
    }
    if (arg1 == 0) {
        TransferAssertFailed(0x20A8);
    }
    temp_r1 = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0xC);
    if ((temp_r1 != NULL) && (arg1 != 0)) {
        temp_r1(arg1);
    }
}

M2C_UNK * GetOrCreateTransferWorker(void) {
    M2C_UNK *var_r0;

    if (gTransferWorkerHolder == NULL) {
        var_r0 = Alloc(4);
        if (var_r0 != NULL) {
            var_r0 = CreateTransferWorker();
        }
        gTransferWorkerHolder = var_r0;
    }
    return gTransferWorkerHolder;
}

void DestroyWorkerSingleton(void) {
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r5;

    temp_r5 = gTransferWorkerHolder;
    if (temp_r5 == NULL) {
        return;
    }
    if (temp_r5 != NULL) {
        temp_r4 = *temp_r5;
        if (temp_r4 != NULL) {
            ReleaseWorkerResources(temp_r4);
            OperatorDelete_02002878(temp_r4);
        }
        OperatorDelete_02002878(temp_r5);
    }
    gTransferWorkerHolder = NULL;
}

