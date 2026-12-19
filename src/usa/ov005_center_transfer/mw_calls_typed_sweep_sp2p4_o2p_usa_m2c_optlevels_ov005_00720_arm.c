/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferContextByte ov005_021ffffc_usa_m2c_sweep_sp2p4_natural_o2p
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31F8 target_02026428
#define Transfer_IsNetworkEntryFlag1Set target_02026624
#define Transfer_IsNetworkEntryFlag2Set target_02026634
#define Transfer_IsFriendRecordValid target_02026644
#define CommitTransferAndSave target_02200088
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern u8 *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_GetByte31F8();
s8 Transfer_IsNetworkEntryFlag1Set();
s8 Transfer_IsNetworkEntryFlag2Set();
s8 Transfer_IsFriendRecordValid();
void CommitTransferAndSave();

void UpdateTransferContextByte(M2C_UNK arg0) {
    s32 temp_r4;
    s8 temp_r0;
    u32 var_r5;
    u8 *temp_r1;

    temp_r4 = GetTransferContext_020263b8();
    var_r5 = 0;
    do {
        M2C_FIELD(&target_021a2b90[var_r5], s8 *, 0x69A) = Transfer_IsNetworkEntryFlag1Set(temp_r4, var_r5);
        M2C_FIELD(&target_021a2b90[var_r5], s8 *, 0x6CC) = Transfer_IsNetworkEntryFlag2Set(temp_r4, var_r5);
        temp_r0 = Transfer_IsFriendRecordValid(temp_r4, var_r5);
        temp_r1 = &target_021a2b90[var_r5];
        var_r5 += 1;
        M2C_FIELD(temp_r1, s8 *, 0x6FE) = temp_r0;
    } while (var_r5 < 0x32U);
    if (Transfer_GetByte31F8(temp_r4) == 0) {
        return;
    }
    CommitTransferAndSave(arg0);
}

