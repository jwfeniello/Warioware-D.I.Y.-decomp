/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPoolEntryInfo main_0201aaec_usa_m2c_records_members_sweep_sp2p4_natural
#define SetIrqDisableBit target_02094b80
#define GetPoolElement target_0201aa14
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_GetPoolElement_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[8];
    u32 field_18;
    u32 field_1c;
};
struct Data_GetPoolEntryInfo_arg0 {
    u8 padding_0[16];
    u8 * field_10;
    u32 * field_14;
    u32 field_18;
    u8 padding_1c[8];
    u32 field_24;
};
struct Data_GetPoolEntryInfo_arg1 {
    u8 field_0;
    u8 padding_1[3];
    u32 field_4;
    u32 field_8;
};
s32 GetPoolElement(struct Data_GetPoolElement_arg0 *, u32);
s32 DisableIrq(void);
s32 SetIrqDisableBit(s32);

s32 GetPoolEntryInfo(struct Data_GetPoolEntryInfo_arg0 *arg0, struct Data_GetPoolEntryInfo_arg1 *arg1) {
    s32 temp_r0;
    u32 temp_r6;

    temp_r0 = DisableIrq();
    temp_r6 = arg0->field_24;
    if (temp_r6 >= (u32) arg0->field_18) {
        SetIrqDisableBit(temp_r0);
        return 0;
    }
    arg1->field_0 = arg0->field_10[temp_r6];
    arg1->field_4 = (u32) GetPoolElement((struct Data_GetPoolElement_arg0 *) arg0, temp_r6);
    arg1->field_8 = arg0->field_14[temp_r6];
    SetIrqDisableBit(temp_r0);
    return 1;
}

