/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpGetBuddyStatus target_0205db20
#define DWCi_GetFriendListIndex target_02219704
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

struct Data_gpGetBuddyStatus_arg2 {
    u32 field_0;
    u32 field_4;
    u8 field_8;
    u8 padding_9[255];
    u8 field_108;
    u8 padding_109[255];
    u32 field_208;
    u32 field_20c;
    u32 field_210;
};
struct Data_func_ov030_02219638_arg1 {
    u32 field_0;
    u8 padding_4[4];
    u32 field_8;
};
extern M2C_UNK target_02252a08;
s32 gpGetBuddyStatus(u32 *, s32, struct Data_gpGetBuddyStatus_arg2 *);
s32 DWCi_GetFriendListIndex(s32);

void ov030_02219638_usa_m2c_records_members_sweep_sp2p4_natural(s32 arg0, struct Data_func_ov030_02219638_arg1 *arg1) {
    struct Data_gpGetBuddyStatus_arg2 sp0;
    s32 temp_r0;

    if (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(s32, u8, u8 *, s32), 0x34) == NULL) {
        return;
    }
    temp_r0 = DWCi_GetFriendListIndex((s32) arg1->field_0);
    if (temp_r0 == -1) {
        return;
    }
    gpGetBuddyStatus((u32 *) arg0, (s32) arg1->field_8, &sp0);
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(s32, u8, u8 *, s32), 0x34)(temp_r0, (u8) sp0.field_4, &sp0.field_108, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x38));
}

