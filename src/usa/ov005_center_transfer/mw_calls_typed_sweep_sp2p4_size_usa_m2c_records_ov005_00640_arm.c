/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferSelectionPreview ov005_021fd0f4_usa_m2c_records_sweep_sp2p4_natural_s
#define SetTransferSelectionPreview target_02201e48
#define SetTransferSelectionControlVisibility target_02201cac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov005_021fd0f4_arg0 {
    u8 padding_0[9553];
    u8 field_2551;
    u8 padding_2552[165];
    u8 field_25f7;
    u32 field_25f8;
};
void SetTransferSelectionControlVisibility(void *, s32, s32);
void SetTransferSelectionPreview(void *, s32, s32, u32);

void UpdateTransferSelectionPreview(struct Data_func_ov005_021fd0f4_arg0 *arg0) {
    s32 var_r5;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x22B84) >= 0) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    arg0->field_25f7 = 0;
    arg0->field_25f8 = 0x14;
    arg0->field_2551 = 0;
    if (var_r5 == 0) {
        arg0->field_2551 = 1;
    }
    SetTransferSelectionControlVisibility(arg0, 0, 0);
    SetTransferSelectionPreview(arg0, 0, var_r5, 0U);
    if (var_r5 != 0) {
        SetTransferSelectionPreview(arg0, 1, 0, 0U);
    }
    M2C_FIELD(arg0, s8 *, 0x28E12) = 0;
    if (arg0->field_2551 == 0) {
        M2C_FIELD(arg0, u8 *, 0x4A24) = (u8) (M2C_FIELD(arg0, u8 *, 0x4A24) | 0x80);
    }
}

