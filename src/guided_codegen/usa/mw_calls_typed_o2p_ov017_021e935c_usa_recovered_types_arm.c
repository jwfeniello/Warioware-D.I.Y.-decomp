/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSelectionFrameButton ov017_021e935c_usa_recovered_types
#define DrawSelectionFrame target_021f2d0c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define ClampCanvasScrollAndUpdateArrows target_021f180c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Data_AnimatePromptTextFromTable_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_AnimatePromptTextFromTable_arg1 {
    u8 padding_0[4];
    struct Data_AnimatePromptTextFromTable_arg1_field4 * field_4;
};
struct Data_AnimatePromptTextFromTable_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[48];
    u32 field_e5c;
    u8 padding_e60[88];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
};
struct Data_func_ov017_021e935c_arg0_field1ce34 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov017_021e935c_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[140];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5384];
    u32 field_23d8;
    u8 padding_23dc[1652];
    u32 field_2a50;
    u16 field_2a54;
    u16 field_2a56;
    u16 field_2a58;
    u8 padding_2a5a[30];
    u32 field_2a78;
    u16 field_2a7c;
    u8 padding_2a7e[100];
    u16 field_2ae2;
    u16 field_2ae4;
    u16 field_2ae6;
    u8 padding_2ae8[36000];
    u8 field_b788;
    u8 field_b789;
    u8 padding_b78a[366];
    u8 field_b8f8;
    u8 field_b8f9;
    u8 padding_b8fa[366];
    u8 field_ba68;
    u8 field_ba69;
    u8 padding_ba6a[366];
    u8 field_bbd8;
    u8 field_bbd9;
    u8 padding_bbda[70082];
    u8 field_1cd9c;
    u8 field_1cd9d;
    u8 padding_1cd9e[9];
    u8 field_1cda7;
    u8 padding_1cda8[1];
    u8 field_1cda9;
    u8 padding_1cdaa[138];
    struct Data_func_ov017_021e935c_arg0_field1ce34 * field_1ce34;
    u32 field_1ce38;
    u16 field_1ce3c;
    u8 padding_1ce3e[3846];
    s32 field_1dd44;
    s32 field_1dd48;
    u32 field_1dd4c;
    u32 field_1dd50;
    s32 field_1dd54;
    s32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    s32 field_1dd64;
    s32 field_1dd68;
    u8 padding_1dd6c[8];
    u32 field_1dd74;
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021e935c_arg1_field4 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov017_021e935c_arg1 {
    u32 field_0;
    struct Data_func_ov017_021e935c_arg1_field4 * field_4;
};
struct Data_func_ov017_021f180c_arg0 {
    u8 padding_0[46984];
    u8 field_b788;
    u8 field_b789;
    u8 padding_b78a[366];
    u8 field_b8f8;
    u8 field_b8f9;
    u8 padding_b8fa[366];
    u8 field_ba68;
    u8 field_ba69;
    u8 padding_ba6a[366];
    u8 field_bbd8;
    u8 field_bbd9;
    u8 padding_bbda[74098];
    u32 field_1dd4c;
    u32 field_1dd50;
    u32 field_1dd54;
    u32 field_1dd58;
    u32 field_1dd5c;
    u32 field_1dd60;
    s32 field_1dd64;
    s32 field_1dd68;
    u8 padding_1dd6c[8];
    u32 field_1dd74;
    u32 field_1dd78;
    u8 padding_1dd7c[28];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021f2d0c_arg0 {
    u8 padding_0[10838];
    u16 field_2a56;
    u16 field_2a58;
    u16 field_2a5a;
    u8 padding_2a5c[28];
    u32 field_2a78;
    u16 field_2a7c;
    u8 padding_2a7e[100];
    u16 field_2ae2;
    u16 field_2ae4;
    u16 field_2ae6;
    u8 padding_2ae8[36000];
    u8 field_b788;
    u8 padding_b789[367];
    u8 field_b8f8;
    u8 padding_b8f9[367];
    u8 field_ba68;
    u8 padding_ba69[367];
    u8 field_bbd8;
    u8 padding_bbd9[70083];
    u8 field_1cd9c;
    u8 padding_1cd9d[4007];
    s32 field_1dd44;
    s32 field_1dd48;
    u8 padding_1dd4c[16];
    u32 field_1dd5c;
    u32 field_1dd60;
    u8 padding_1dd64[52];
    u32 field_1dd98;
    u8 padding_1dd9c[64];
    s32 field_1dddc;
    s32 field_1dde0;
};
struct Data_func_ov017_021f311c_arg0_field1ce34 {
    u8 padding_0[12];
    u32 field_c;
    u32 field_10;
};
struct Data_func_ov017_021f311c_arg0 {
    u8 padding_0[10832];
    u32 field_2a50;
    u16 field_2a54;
    u8 padding_2a56[107334];
    u8 field_1cd9c;
    u8 field_1cd9d;
    u8 padding_1cd9e[9];
    u8 field_1cda7;
    u8 padding_1cda8[1];
    u8 field_1cda9;
    u8 padding_1cdaa[138];
    struct Data_func_ov017_021f311c_arg0_field1ce34 * field_1ce34;
    u32 field_1ce38;
    u16 field_1ce3c;
    u8 padding_1ce3e[3862];
    s32 field_1dd54;
    s32 field_1dd58;
};

u32 DrawSelectionFrame(struct Data_func_ov017_021f2d0c_arg0 *);
void ActivateButtonAndPlaySound(void *, u32 *, s32, s32, s32);
void AnimatePromptTextFromTable(struct Data_AnimatePromptTextFromTable_arg0 *, struct Data_AnimatePromptTextFromTable_arg1 *, s32, s32);
void ClampCanvasScrollAndUpdateArrows(struct Data_func_ov017_021f180c_arg0 *);
void target_021f311c(struct Data_func_ov017_021f311c_arg0 *);

void ToggleSelectionFrameButton(struct Data_func_ov017_021e935c_arg0 *arg0, struct Data_func_ov017_021e935c_arg1 *arg1) {
    s32 outgoing_0;
    s32 var_ip;
    u8 temp_r0;
    s32 var_r2;
    s32 var_r2_2;

    if (arg0->field_1cda7 == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    arg0->field_1cda7 = var_r2;
    ClampCanvasScrollAndUpdateArrows((struct Data_func_ov017_021f180c_arg0 *) arg0);
    DrawSelectionFrame((struct Data_func_ov017_021f2d0c_arg0 *) arg0);
    target_021f311c((struct Data_func_ov017_021f311c_arg0 *) arg0);
    temp_r0 = arg0->field_1cda7;
    if (temp_r0 == 0) {
        var_ip = 1;
    } else {
        var_ip = 0;
    }
    if (temp_r0 == 0) {
        var_r2_2 = 1;
    } else {
        var_r2_2 = 0;
    }
    outgoing_0 = var_ip;
    ActivateButtonAndPlaySound(arg0, &arg1->field_0, var_r2_2, 1, outgoing_0);
    AnimatePromptTextFromTable((struct Data_AnimatePromptTextFromTable_arg0 *) arg0, (struct Data_AnimatePromptTextFromTable_arg1 *) arg1, (s32) arg0->field_1cda7, 0);
}
