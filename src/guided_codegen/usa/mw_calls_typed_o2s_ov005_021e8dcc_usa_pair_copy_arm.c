/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferRestoreStateAndResetB ov005_021e8dcc_usa_pair_copy
#define HandleTransferChannelChoiceState target_021ffa80
#define ValidateTransferArchive target_022013c0
#define RestoreTransferState target_021e6ec4
#define ResetTransferRecordStatistics target_02202a14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov005_021e6ec4_arg0 {
    u8 padding_0[9748];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
};
struct Data_func_ov005_021e8dcc_arg0_field28e7c {
    u8 padding_0[100];
    u32 field_64;
};
struct Data_func_ov005_021e8dcc_arg0 {
    u8 padding_0[9608];
    u32 field_2588;
    u32 field_258c;
    u8 padding_2590[40];
    u32 field_25b8;
    u8 padding_25bc[88];
    u32 field_2614;
    u32 field_2618;
    u8 padding_261c[3];
    u8 field_261f;
    u8 padding_2620[157788];
    struct Data_func_ov005_021e8dcc_arg0_field28e7c * field_28e7c;
};
struct Data_func_ov005_021ffa80_arg0 {
    u8 padding_0[167548];
    u32 field_28e7c;
};

extern M2C_UNK target_02205fa0;
s32 HandleTransferChannelChoiceState(struct Data_func_ov005_021ffa80_arg0 *, s32, s32, s32);
s32 ValidateTransferArchive(void *, s32);
void RestoreTransferState(struct Data_func_ov005_021e6ec4_arg0 *);
void ResetTransferRecordStatistics(void *, void **);

void TransferRestoreStateAndResetB(struct Data_func_ov005_021e8dcc_arg0 *arg0) {
    arg0->field_2618 = arg0->field_28e7c->field_64;
    if (HandleTransferChannelChoiceState((struct Data_func_ov005_021ffa80_arg0 *) arg0, 0, 1, 0) == 0) {
        return;
    }
    if (ValidateTransferArchive(arg0, (s32) arg0->field_25b8) == 0) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return;
    }
    RestoreTransferState((struct Data_func_ov005_021e6ec4_arg0 *) arg0);
    ResetTransferRecordStatistics(arg0, (void **) arg0->field_25b8);
    { typedef struct { u32 x; u32 y; } Pair; *(Pair *)&(arg0->field_2588) = *(const Pair *)&(M2C_FIELD(&target_02205fa0, u32 *, 0x408)); }
}
