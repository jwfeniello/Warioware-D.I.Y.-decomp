/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferQueueChannelRequestState ov005_021e9bb4_usa_pair_copy
#define HandleTransferChannelChoiceState target_021ffa80
#define QueueTransferChannelRequest target_021ff5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov005_021e9bb4_arg0_field28e7c_fieldc {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021e9bb4_arg0_field28e7c {
    u8 padding_0[12];
    struct Data_func_ov005_021e9bb4_arg0_field28e7c_fieldc * field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 field_2c;
    u8 field_2d;
    u8 padding_2e[2];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u8 padding_44[12];
    u32 field_50;
    u32 field_54;
};
struct Data_func_ov005_021e9bb4_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u32 field_25bc;
    u8 padding_25c0[157884];
    struct Data_func_ov005_021e9bb4_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021ff5e0_arg0_field28e7c_fieldc {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov005_021ff5e0_arg0_field28e7c {
    u8 padding_0[12];
    struct Data_func_ov005_021ff5e0_arg0_field28e7c_fieldc * field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u8 field_2c;
    u8 field_2d;
    u8 padding_2e[2];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u8 padding_44[12];
    u32 field_50;
    u32 field_54;
};
struct Data_func_ov005_021ff5e0_arg0 {
    u8 padding_0[167548];
    struct Data_func_ov005_021ff5e0_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021ffa80_arg0 {
    u8 padding_0[167548];
    u32 field_28e7c;
};

extern M2C_UNK target_02204fa0;
s32 HandleTransferChannelChoiceState(struct Data_func_ov005_021ffa80_arg0 *, s32, s32, s32);
void QueueTransferChannelRequest(struct Data_func_ov005_021ff5e0_arg0 *, s32, void *, s32);

void TransferQueueChannelRequestState(struct Data_func_ov005_021e9bb4_arg0 *arg0) {
    u32 temp_r1;

    if (HandleTransferChannelChoiceState((struct Data_func_ov005_021ffa80_arg0 *) arg0, 1, 0, 0) == 0) {
        return;
    }
    arg0->field_25bc = 0;
    temp_r1 = arg0->field_25b8;
    switch (temp_r1) {
    case 2:
        arg0->field_25bc = 0x3800;
        break;
    case 0:
        arg0->field_25bc = 0x10000;
        break;
    case 1:
        arg0->field_25bc = 0x2000;
        break;
    }
    QueueTransferChannelRequest((struct Data_func_ov005_021ff5e0_arg0 *) arg0, 0, &arg0->padding_0[0x1BC] + 0x2400, 4);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(arg0->field_2588) = *(const Pair *)&(M2C_FIELD(&target_02204fa0, u32 *, 0xC98)); }
}
