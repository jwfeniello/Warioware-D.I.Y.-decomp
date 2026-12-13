/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnFriendDeleted main_02024664_usa_m2c_records_members_sweep_sp2p4_natural
#define TransferAssertFailed target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

struct Data_ClearNetworkBuffer_arg2 {
    u8 padding_0[2];
    u8 field_2;
    u8 field_3;
    u8 padding_4[124];
    u32 * field_80;
    u8 padding_84[8];
    s32 field_8c;
};
void TransferAssertFailed(s32);

void OnFriendDeleted(s32 arg0, s32 arg1, struct Data_ClearNetworkBuffer_arg2 *arg2) {
    if (arg2->field_80 == NULL) {
        TransferAssertFailed(0x16D7);
    }
    if ((arg0 < 0) || (arg0 >= (s32) arg2->field_8c)) {
        TransferAssertFailed(0x16D8);
    }
    if ((arg1 < 0) || (arg1 >= (s32) arg2->field_8c)) {
        TransferAssertFailed(0x16D9);
    }
    if (arg0 != arg2->field_80[arg0]) {
        TransferAssertFailed(0x16DC);
    }
    arg2->field_80[arg0] = (u32) arg1;
    arg2->field_2 = 1;
    arg2->field_3 = 1;
}

