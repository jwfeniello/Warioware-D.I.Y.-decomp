/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferState main_0202570c_usa_m2c_abi_sweep_sp2p4_natural
#define SetWorkerBusyFlagChecked main_020257b8_usa_m2c_abi_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
#define gTransferWorkerHolder target_021a2b38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK TransferAssertFailed();
extern void **gTransferWorkerHolder;

void ClearTransferState(s32 arg0, s32 arg1) {
    void *temp_r4;

    temp_r4 = *gTransferWorkerHolder;
    if (temp_r4 == NULL) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        return;
    }
    if (temp_r4 == NULL) {
        TransferAssertFailed(0x1BDC);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        TransferAssertFailed(0x1BDD);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        TransferAssertFailed(0x1BDE);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        TransferAssertFailed(0x1BDF);
    }
    M2C_FIELD(temp_r4, u8 *, 0xFDE) = 1U;
    M2C_FIELD(temp_r4, s32 *, 0xFE0) = arg0;
    M2C_FIELD(temp_r4, s32 *, 0xFE4) = arg1;
}

void SetWorkerBusyFlagChecked(void) {
    void *temp_r4;

    temp_r4 = *gTransferWorkerHolder;
    if (temp_r4 == NULL) {
        TransferAssertFailed(0x1BF0);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        TransferAssertFailed(0x1BF1);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE8) == 0) {
        TransferAssertFailed(0x1BF2);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE9) != 0) {
        TransferAssertFailed(0x1BF3);
    }
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, u8 *, 0xFE9) = 1U;
    }
}

