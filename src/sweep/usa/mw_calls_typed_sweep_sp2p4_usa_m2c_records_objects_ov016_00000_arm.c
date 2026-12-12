/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordSelectionAndHideControls ov016_021e0ed0_usa_m2c_records_objects_sweep_sp2p4_both
#define UpdateSceneWidgetVisibility ov016_021e0f70_usa_m2c_records_objects_sweep_sp2p4_both
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define OpenScenePaletteScreen target_021e3470
#define SetAnimationActive target_0200ee2c
#define OpenRecordSelectionScreen target_021e2ffc
#define ShowRecordScenePrompt_021e390c target_021e390c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[72];
    u32 field_48;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov016_021e0ed0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[50795];
    u32 field_c6c4;
};
struct Data_func_ov016_021e0f70_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[50795];
    u32 field_c6c4;
};
struct Data_func_ov016_021e2ffc_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e3470_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov016_021e390c_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
u32 SeekControlAnimationToEnd();
void SetControlVisibility();
void SetAnimationActive();
void OpenRecordSelectionScreen();
void OpenScenePaletteScreen();
void ShowRecordScenePrompt_021e390c();

void OpenRecordSelectionAndHideControls(struct Data_func_ov016_021e0ed0_arg0 *arg0, void *arg1) {
    u32 temp_r1;

    arg0->field_58 &= ~0x80;
    temp_r1 = arg0->field_c6c4;
    switch (temp_r1) {
    case 1:
        OpenRecordSelectionScreen((struct Data_func_ov016_021e2ffc_arg0 *) arg0);
        SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 0);
        break;
    case 2:
        OpenScenePaletteScreen((struct Data_func_ov016_021e3470_arg0 *) arg0);
        SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    }
    M2C_FIELD(arg0, u32 *, 0xC6C0) = (u32) arg0->field_c6c4;
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void UpdateSceneWidgetVisibility(struct Data_func_ov016_021e0f70_arg0 *arg0, void *arg1) {
    u32 temp_r1;

    arg0->field_58 &= ~0x80;
    temp_r1 = arg0->field_c6c4;
    switch (temp_r1) {
    case 2:
        OpenScenePaletteScreen((struct Data_func_ov016_021e3470_arg0 *) arg0);
        SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_59[0x697] + 0x5000));
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    case 3:
        ShowRecordScenePrompt_021e390c((struct Data_func_ov016_021e390c_arg0 *) arg0);
        SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->padding_59[0x807] + 0x5000));
        SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_59[0x807] + 0x5000), 1);
        break;
    }
    M2C_FIELD(arg0, u32 *, 0xC6C0) = (u32) arg0->field_c6c4;
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

