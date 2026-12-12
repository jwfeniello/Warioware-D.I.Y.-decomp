/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuEntryButton ov004_021e5084_usa_m2c_records_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimateModeSelectionWidget target_021e4f64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov004_021e5084_arg0 {
    u8 padding_0[11065];
    u8 field_2b39;
};
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void MoveControlToControl(void *, void *);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimateModeSelectionWidget(void *, s32);

void SelectMenuEntryButton(struct Data_func_ov004_021e5084_arg0 *arg0, u8 arg1) {
    s32 outgoing_0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;

    if (arg0->field_2b39 == 0) {
        SetControlVisibility(((void *)arg0) + 0x17F00, 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x70] + 0x18000), 0);
        SetControlVisibility(((void *)arg0) + 0x17940, 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xAB0] + 0x17000), 0);
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, &arg0->padding_0[0x660] + 0x17000, 0U, -1, outgoing_0);
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, &arg0->padding_0[0x7D0] + 0x17000, 0U, -1, outgoing_0);
    } else if (M2C_FIELD(arg0, u8 *, 0x2B3A) == 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x70] + 0x18000), 0);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xAB0] + 0x17000), 0);
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, &arg0->padding_0[0x7D0] + 0x17000, 0U, -1, outgoing_0);
    }
    temp_r0 = arg0->padding_0[0x2B38];
    if ((temp_r0 != 0) && ((u32) temp_r0 < 7U)) {
        MoveControlToControl(&arg0->padding_0[0x1E0] + 0x18000, &arg0->padding_0[0xD90] + 0x17000);
    } else {
        temp_r0_2 = arg0->field_2b39;
        if ((temp_r0_2 != 0) && ((u32) temp_r0_2 < 9U)) {
            MoveControlToControl(&arg0->padding_0[0x1E0] + 0x18000, ((void *)arg0) + 0x17F00);
        } else {
            temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x2B3A);
            if ((temp_r0_3 != 0) && ((u32) temp_r0_3 < 9U)) {
                MoveControlToControl(&arg0->padding_0[0x1E0] + 0x18000, &arg0->padding_0[0x70] + 0x18000);
            } else {
                SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0x1E0] + 0x18000), 0);
            }
        }
    }
    AnimateModeSelectionWidget(arg0, (s32) arg1);
}

