/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStageLayerBlendAndVisibility ov021_021ed0b4_usa_m2c_records_members_sweep_sp2p4_natural
#define SetControlVisibility target_0200ea20
#define SetStageLayerBlendLevel target_021ed250
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_func_ov021_021ed0b4_arg0 {
    u8 padding_0[287144];
    u32 field_461a8;
};
struct Data_func_ov021_021ed0b4_arg1 {
    u8 padding_0[22];
    s16 field_16;
};
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetStageLayerBlendLevel(void *, s32);

void UpdateStageLayerBlendAndVisibility(struct Data_func_ov021_021ed0b4_arg0 *arg0, struct Data_func_ov021_021ed0b4_arg1 *arg1, s32 arg2) {
    s16 var_r4;
    s32 temp_r1;
    u32 temp_r0;
    u32 temp_r0_2;

    var_r4 = arg1->field_16 - 2;
    if ((s32) var_r4 <= 0x4D) {
        var_r4 = 0x4D;
        if (arg0->field_461a8 == 0) {
            arg0->field_461a8 = (u32) arg2;
        }
    }
    temp_r0 = arg0->field_461a8;
    if (temp_r0 == 0) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) arg1, 1);
    } else if ((s32) (arg2 - temp_r0) >= 8) {
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) arg1, 0);
    }
    temp_r1 = arg2 + 0x294;
    arg1->field_16 = var_r4;
    if (temp_r1 < 0x2F9) {
        return;
    }
    temp_r0_2 = 0x319 - temp_r1;
    SetStageLayerBlendLevel(arg0, ((s32) (temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1) - 0x10);
}

