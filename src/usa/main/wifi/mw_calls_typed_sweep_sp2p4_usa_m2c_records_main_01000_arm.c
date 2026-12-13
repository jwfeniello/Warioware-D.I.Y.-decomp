/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseWorkerEntry main_02021ea0_usa_m2c_records_sweep_sp2p4_natural
#define IsNetworkEntryFlag1Set main_02021eec_usa_m2c_records_sweep_sp2p4_natural
#define IsNetworkEntryFlag2Set main_02021f44_usa_m2c_records_sweep_sp2p4_natural
#define ProcessWorkerEntry main_02021ff4_usa_m2c_records_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
#define GetNetworkStatusFlags target_020249b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_ReleaseWorkerEntry_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_IsNetworkEntryFlag1Set_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_IsNetworkEntryFlag2Set_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
struct Data_ProcessWorkerEntry_arg0 {
    u8 padding_0[12748];
    u32 field_31cc;
};
s32 GetNetworkStatusFlags(s32);
s32 target_02245634(void *, void *);
void TransferAssertFailed(s32);
void target_0224560c(void *);

void ReleaseWorkerEntry(struct Data_ReleaseWorkerEntry_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        TransferAssertFailed(0x7DC);
    }
    target_0224560c((void *) ((arg1 * 0xC) + arg0->field_31cc));
}

s32 IsNetworkEntryFlag1Set(struct Data_IsNetworkEntryFlag1Set_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        TransferAssertFailed(0x7F1);
    }
    if (GetNetworkStatusFlags((arg1 * 0xC) + arg0->field_31cc) & 1) {
        return 1;
    }
    return 0;
}

s32 IsNetworkEntryFlag2Set(struct Data_IsNetworkEntryFlag2Set_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        TransferAssertFailed(0x7F8);
    }
    if (GetNetworkStatusFlags((arg1 * 0xC) + arg0->field_31cc) & 2) {
        return 1;
    }
    return 0;
}

void ProcessWorkerEntry(struct Data_ProcessWorkerEntry_arg0 *arg0, u32 arg1) {
    if ((arg0->field_31cc == 0) || (arg1 >= (u32) M2C_FIELD(arg0, u32 *, 0x8C))) {
        TransferAssertFailed(0x806);
    }
    target_02245634(M2C_FIELD(arg0, void **, 0x31C0), (void *) ((arg1 * 0xC) + arg0->field_31cc));
}

