/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorOptionFlagButton ov017_021ea130_usa_pointees
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_func_ov017_021ea130_arg0 {
    u8 padding_0[118174];
    u8 field_1cd9e;
    u8 padding_1cd9f[28854];
    u8 field_23e55;
};
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);

void ToggleEditorOptionFlagButton(struct Data_func_ov017_021ea130_arg0 *arg0, s32 arg1) {
    s32 outgoing_0;
    u32 var_r1;

    if (arg0->field_23e55 == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    arg0->field_23e55 = var_r1;
    if (var_r1 & 0xFF) {
        outgoing_0 = -1;
        ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    } else {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) arg1, 1U, 1, outgoing_0);
    }
    AnimatePromptTextFromTable(arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_23e55, 0);
    arg0->field_1cd9e = 1;
}

