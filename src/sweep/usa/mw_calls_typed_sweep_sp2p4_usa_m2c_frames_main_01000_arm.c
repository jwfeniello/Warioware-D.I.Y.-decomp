/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitFriendCodeEntry main_020220cc_usa_m2c_sweep_sp2p4_frame_18
#define MemClearWrapper target_02020b8c
#define CompareSaveRecordEntries target_02024fd8
#define SendPacketAndRecordResult target_02024a88
#define FindOrInsertEntry target_02024bf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MemClearWrapper();
M2C_UNK CompareSaveRecordEntries();
s32 SendPacketAndRecordResult();
s32 FindOrInsertEntry();

s32 CommitFriendCodeEntry(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5) {
    struct {
        s32 sp4;
        s32 sp8;
        s32 spC;
        u8 pad_10[8];
    } frame;

    s32 var_r4;

    if (M2C_FIELD(arg0, u8 *, 1) == 0) {
        MemClearWrapper(0x877);
    }
    frame.sp4 = arg1;
    frame.sp8 = arg2;
    if (SendPacketAndRecordResult(arg0, &frame.spC, &frame.sp4) == 0) {
        var_r4 = 2;
    } else {
        var_r4 = FindOrInsertEntry(arg0, &frame.spC, arg3, arg4, (s32) arg5);
    }
    CompareSaveRecordEntries(arg0);
    return var_r4;
}

