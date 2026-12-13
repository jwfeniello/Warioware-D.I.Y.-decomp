/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferToggleState ov005_021e5cbc_usa_m2c_records_objects_sweep_sp2p4_args
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferWidgetAnimations target_022025a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov005_021e5cbc_arg0 {
    u8 padding_0[9642];
    u8 field_25aa;
};
struct Data_func_ov005_02201b00_arg0 {
    u8 padding_0[9564];
    u32 field_255c;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02206030;
void RefreshTransferPanelEntrySprites();
void SetTransferWidgetAnimations();

void SetTransferToggleState(struct Data_func_ov005_021e5cbc_arg0 *arg0, void *arg1, u8 arg2) {
    u32 var_r1;

    if (arg0->field_25aa == arg2) {
        return;
    }
    arg0->field_25aa = arg2;
    if (arg2 != 0) {
        var_r1 = 6;
    } else {
        var_r1 = 7;
    }
    SetTransferWidgetAnimations(arg0, var_r1);
    RefreshTransferPanelEntrySprites((struct Data_func_ov005_02201b00_arg0 *) arg0, arg1, M2C_FIELD(&target_02206030, const Copy2 *, 0x0));
    M2C_FIELD(arg0, s32 *, 0x2534) = 0;
}

