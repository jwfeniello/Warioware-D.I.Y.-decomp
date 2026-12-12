/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorChoiceGridPanel ov019_021ffe5c_usa_recovered_types
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ReadRuleBits target_0202d690
#define DrawEditorPromptBackground target_02038ca0
#define ClampUnsigned_021e389c target_021e389c
#define UpdateObjectSelectorButtons target_021f8a94
#define LoadEditorBackgrounds target_021f168c
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define HideInactiveEditorPanel target_021e9ca4
#define ResetEditorPanelControlVisibility target_021fc9c0
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define ShowEditorCursorWidget target_02203568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_LoadBackgroundDefault_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[8];
    u32 field_10;
    u8 padding_14[8];
    u32 field_1c;
    u8 padding_20[8];
    u32 field_28;
};
struct Data_FillTilemapRange_arg0 {
    u8 padding_0[8];
    u16 field_8;
};
struct Data_LoadScreenTilemap_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_FillTilemapSequence_arg0 {
    u8 padding_0[4];
    u32 field_4;
    u8 padding_8[2];
    u16 field_a;
    u16 field_c;
    u16 field_e;
};
struct Data_GetMessageString_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_DrawEditorPromptBackground_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_DrawEditorPromptBackground_arg1 {
    u8 padding_0[8];
    u32 field_8;
};
struct Data_func_ov019_021e9ca4_arg0 {
    u8 padding_0[14300];
    s32 field_37dc;
    u8 padding_37e0[4];
    u8 field_37e4;
    u8 padding_37e5[23];
    void * field_37fc;
    u32 field_3800;
    u8 padding_3804[12];
    u32 field_3810;
    u8 padding_3814[80];
    u32 field_3864;
    s32 field_3868;
    u32 field_386c;
    s32 field_3870;
};
struct Data_func_ov019_021f168c_arg0 {
    u8 padding_0[383888];
    u32 field_5db90;
    u32 field_5db94;
    u8 padding_5db98[4204];
    u32 field_5ec04;
    u16 field_5ec08;
    u8 padding_5ec0a[6];
    u32 field_5ec10;
    u16 field_5ec14;
    u8 padding_5ec16[66];
    s32 field_5ec58;
    u8 padding_5ec5c[8];
    u8 field_5ec64;
};
struct Data_func_ov019_021f8a94_arg0 {
    u8 padding_0[49636];
    u16 field_c1e4;
    u16 field_c1e6;
    u8 padding_c1e8[8];
    u8 field_c1f0;
    u8 field_c1f1;
    u8 padding_c1f2[128374];
    u32 field_2b768;
    u8 padding_2b76c[168];
    u32 field_2b814;
};
struct Data_func_ov019_021fc9c0_arg0 {
    u8 padding_0[11724];
    s32 field_2dcc;
    u8 padding_2dd0[4];
    u8 field_2dd4;
    u8 padding_2dd5[23];
    void * field_2dec;
    u32 field_2df0;
    u8 padding_2df4[12];
    u32 field_2e00;
    u8 padding_2e04[80];
    u32 field_2e54;
    s32 field_2e58;
    u32 field_2e5c;
    s32 field_2e60;
    u8 padding_2e64[216];
    s32 field_2f3c;
    u8 padding_2f40[4];
    u8 field_2f44;
    u8 padding_2f45[23];
    void * field_2f5c;
    u32 field_2f60;
    u8 padding_2f64[12];
    u32 field_2f70;
    u8 padding_2f74[80];
    u32 field_2fc4;
    s32 field_2fc8;
    u32 field_2fcc;
    s32 field_2fd0;
    u8 padding_2fd4[960];
    u8 field_3394;
    u8 padding_3395[15];
    s16 field_33a4;
    u8 padding_33a6[2];
    u8 field_33a8;
    u8 padding_33a9[7];
    u32 field_33b0;
    u8 padding_33b4[12];
    u32 field_33c0;
    u8 padding_33c4[72];
    u32 field_340c;
    s32 field_3410;
    u32 field_3414;
    s32 field_3418;
    u32 field_341c;
    s32 field_3420;
    u8 padding_3424[224];
    u8 field_3504;
    u8 padding_3505[15];
    s16 field_3514;
    u8 padding_3516[2];
    u8 field_3518;
    u8 padding_3519[7];
    u32 field_3520;
    u8 padding_3524[12];
    u32 field_3530;
    u8 padding_3534[72];
    u32 field_357c;
    s32 field_3580;
    u32 field_3584;
    s32 field_3588;
    u32 field_358c;
    s32 field_3590;
    u8 padding_3594[224];
    u8 field_3674;
    u8 padding_3675[15];
    s16 field_3684;
    u8 padding_3686[2];
    u8 field_3688;
    u8 padding_3689[7];
    u32 field_3690;
    u8 padding_3694[12];
    u32 field_36a0;
    u8 padding_36a4[72];
    u32 field_36ec;
    s32 field_36f0;
    u32 field_36f4;
    s32 field_36f8;
    u32 field_36fc;
    s32 field_3700;
    u8 padding_3704[216];
    s32 field_37dc;
    u8 padding_37e0[4];
    u8 field_37e4;
    u8 padding_37e5[23];
    void * field_37fc;
    u32 field_3800;
    u8 padding_3804[12];
    u32 field_3810;
    u8 padding_3814[80];
    u32 field_3864;
    s32 field_3868;
    u32 field_386c;
    s32 field_3870;
    u8 padding_3874[216];
    s32 field_394c;
    u8 padding_3950[4];
    u8 field_3954;
    u8 padding_3955[23];
    void * field_396c;
    u32 field_3970;
    u8 padding_3974[12];
    u32 field_3980;
    u8 padding_3984[80];
    u32 field_39d4;
    s32 field_39d8;
    u32 field_39dc;
    s32 field_39e0;
    u8 padding_39e4[216];
    s32 field_3abc;
    u8 padding_3ac0[4];
    u8 field_3ac4;
    u8 padding_3ac5[23];
    void * field_3adc;
    u32 field_3ae0;
    u8 padding_3ae4[12];
    u32 field_3af0;
    u8 padding_3af4[80];
    u32 field_3b44;
    s32 field_3b48;
    u32 field_3b4c;
    s32 field_3b50;
    u8 padding_3b54[216];
    s32 field_3c2c;
    u8 padding_3c30[4];
    u8 field_3c34;
    u8 padding_3c35[23];
    void * field_3c4c;
    u32 field_3c50;
    u8 padding_3c54[12];
    u32 field_3c60;
    u8 padding_3c64[80];
    u32 field_3cb4;
    s32 field_3cb8;
    u32 field_3cbc;
    s32 field_3cc0;
    u8 padding_3cc4[216];
    s32 field_3d9c;
    u8 padding_3da0[4];
    u8 field_3da4;
    u8 padding_3da5[23];
    void * field_3dbc;
    u32 field_3dc0;
    u8 padding_3dc4[12];
    u32 field_3dd0;
    u8 padding_3dd4[80];
    u32 field_3e24;
    s32 field_3e28;
    u32 field_3e2c;
    s32 field_3e30;
    u8 padding_3e34[216];
    s32 field_3f0c;
    u8 padding_3f10[4];
    u8 field_3f14;
    u8 padding_3f15[23];
    void * field_3f2c;
    u32 field_3f30;
    u8 padding_3f34[12];
    u32 field_3f40;
    u8 padding_3f44[80];
    u32 field_3f94;
    s32 field_3f98;
    u32 field_3f9c;
    s32 field_3fa0;
    u8 padding_3fa4[216];
    s32 field_407c;
    u8 padding_4080[4];
    u8 field_4084;
    u8 padding_4085[23];
    void * field_409c;
    u32 field_40a0;
    u8 padding_40a4[12];
    u32 field_40b0;
    u8 padding_40b4[80];
    u32 field_4104;
    s32 field_4108;
    u32 field_410c;
    s32 field_4110;
    u8 padding_4114[216];
    s32 field_41ec;
    u8 padding_41f0[4];
    u8 field_41f4;
    u8 padding_41f5[23];
    void * field_420c;
    u32 field_4210;
    u8 padding_4214[12];
    u32 field_4220;
    u8 padding_4224[80];
    u32 field_4274;
    s32 field_4278;
    u32 field_427c;
    s32 field_4280;
    u8 padding_4284[216];
    s32 field_435c;
    u8 padding_4360[4];
    u8 field_4364;
    u8 padding_4365[23];
    void * field_437c;
    u32 field_4380;
    u8 padding_4384[12];
    u32 field_4390;
    u8 padding_4394[80];
    u32 field_43e4;
    s32 field_43e8;
    u32 field_43ec;
    s32 field_43f0;
    u8 padding_43f4[216];
    s32 field_44cc;
    u8 padding_44d0[4];
    u8 field_44d4;
    u8 padding_44d5[23];
    void * field_44ec;
    u32 field_44f0;
    u8 padding_44f4[12];
    u32 field_4500;
    u8 padding_4504[80];
    u32 field_4554;
    s32 field_4558;
    u32 field_455c;
    s32 field_4560;
    u8 padding_4564[216];
    s32 field_463c;
    u8 padding_4640[4];
    u8 field_4644;
    u8 padding_4645[23];
    void * field_465c;
    u32 field_4660;
    u8 padding_4664[12];
    u32 field_4670;
    u8 padding_4674[80];
    u32 field_46c4;
    s32 field_46c8;
    u32 field_46cc;
    s32 field_46d0;
    u8 padding_46d4[216];
    s32 field_47ac;
    u8 padding_47b0[4];
    u8 field_47b4;
    u8 padding_47b5[23];
    void * field_47cc;
    u32 field_47d0;
    u8 padding_47d4[12];
    u32 field_47e0;
    u8 padding_47e4[80];
    u32 field_4834;
    s32 field_4838;
    u32 field_483c;
    s32 field_4840;
    u8 padding_4844[216];
    s32 field_491c;
    u8 padding_4920[4];
    u8 field_4924;
    u8 padding_4925[23];
    void * field_493c;
    u32 field_4940;
    u8 padding_4944[12];
    u32 field_4950;
    u8 padding_4954[80];
    u32 field_49a4;
    s32 field_49a8;
    u32 field_49ac;
    s32 field_49b0;
    u8 padding_49b4[216];
    s32 field_4a8c;
    u8 padding_4a90[4];
    u8 field_4a94;
    u8 padding_4a95[23];
    void * field_4aac;
    u32 field_4ab0;
    u8 padding_4ab4[12];
    u32 field_4ac0;
    u8 padding_4ac4[80];
    u32 field_4b14;
    s32 field_4b18;
    u32 field_4b1c;
    s32 field_4b20;
};
struct Data_func_ov019_021ffe5c_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[8483];
    u8 field_2dd4;
    u8 padding_2dd5[367];
    u8 field_2f44;
    u8 padding_2f45[1103];
    u8 field_3394;
    u8 padding_3395[27];
    u32 field_33b0;
    u8 padding_33b4[336];
    u8 field_3504;
    u8 padding_3505[27];
    u32 field_3520;
    u8 padding_3524[336];
    u8 field_3674;
    u8 padding_3675[27];
    u32 field_3690;
    u8 padding_3694[336];
    u8 field_37e4;
    u8 padding_37e5[367];
    u8 field_3954;
    u8 padding_3955[367];
    u8 field_3ac4;
    u8 padding_3ac5[367];
    u8 field_3c34;
    u8 padding_3c35[367];
    u8 field_3da4;
    u8 padding_3da5[367];
    u8 field_3f14;
    u8 padding_3f15[367];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
    u8 padding_44d5[367];
    u8 field_4644;
    u8 padding_4645[367];
    u8 field_47b4;
    u8 padding_47b5[367];
    u8 field_4924;
    u8 padding_4925[367];
    u8 field_4a94;
    u8 padding_4a95[24439];
    u16 field_aa0c;
    u16 field_aa0e;
    u8 padding_aa10[8];
    u8 field_aa18;
    u8 field_aa19;
    u8 padding_aa1a[54];
    u32 field_aa50;
    u32 field_aa54;
    s32 field_aa58;
    u8 padding_aa5c[80];
    u32 field_aaac;
    u32 field_aab0;
    u8 padding_aab4[60];
    u8 field_aaf0;
    u8 field_aaf1;
    u8 padding_aaf2[5886];
    u8 field_c1f0;
    u8 field_c1f1;
    u8 padding_c1f2[5874];
    u16 field_d8e4;
    u16 field_d8e6;
    u8 padding_d8e8[8];
    u8 field_d8f0;
    u8 field_d8f1;
    u8 padding_d8f2[146];
    u32 field_d984;
    u32 field_d988;
    u8 padding_d98c[122276];
    s32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u8 padding_2b76c[124];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 field_2b7f1;
    u8 field_2b7f2;
    u8 padding_2b7f3[33];
    u32 field_2b814;
    u8 padding_2b818[60];
    u8 field_2b854;
    u8 padding_2b855[205627];
    u32 field_5db90;
    u32 field_5db94;
    u8 padding_5db98[4288];
    s32 field_5ec58;
    u8 padding_5ec5c[8];
    u8 field_5ec64;
};
struct Data_func_ov019_022032e4_arg1 {
    u8 padding_0[20];
    s16 field_14;
    s16 field_16;
    u8 padding_18[8];
    u8 field_20;
    u8 field_21;
    u8 padding_22[22];
    s16 field_38;
    s16 field_3a;
    u8 padding_3c[12];
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u32 field_5c;
    s32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_02203568_arg0 {
    u8 padding_0[55524];
    s16 field_d8e4;
    s16 field_d8e6;
    u8 padding_d8e8[8];
    u8 field_d8f0;
    u8 field_d8f1;
    u8 padding_d8f2[22];
    s16 field_d908;
    s16 field_d90a;
    u8 padding_d90c[12];
    u32 field_d918;
    u8 padding_d91c[104];
    u32 field_d984;
    u32 field_d988;
    u8 padding_d98c[122568];
    u8 field_2b854;
};

extern s32 gMessageBank;
extern s32 target_0220f31c;
extern s32 target_0220f328;
extern s32 target_0220f444;
extern struct Data_LoadBackgroundDefault_arg0 target_021a0a6c;
extern struct Data_LoadScreenTilemap_arg0 target_021a0ad0;
extern struct Data_FillTilemapSequence_arg0 target_021a0b0c;
extern u8 target_0220f170;
struct Data_GetMessageString_result * GetMessageString(M2C_UNK *, s32);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void LoadTwoResources(u8 *);
void LoadBackgroundDefault(struct Data_LoadBackgroundDefault_arg0 *, s32, M2C_UNK *, s32);
void FillTilemapRange(struct Data_FillTilemapRange_arg0 *, u16);
void LoadScreenTilemap(struct Data_LoadScreenTilemap_arg0 *, M2C_UNK *, s32, s32);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void DrawEditorPromptBackground(struct Data_DrawEditorPromptBackground_arg0 *, struct Data_DrawEditorPromptBackground_arg1 *, s32);
void HideInactiveEditorPanel(struct Data_func_ov019_021e9ca4_arg0 *);
void LoadEditorBackgrounds(struct Data_func_ov019_021f168c_arg0 *, s32);
void UpdateObjectSelectorButtons(struct Data_func_ov019_021f8a94_arg0 *, s32, s32, s32, s32, s32, s32);
void ResetEditorPanelControlVisibility(struct Data_func_ov019_021fc9c0_arg0 *);
void ShowSlidingEditorControl_022032e4(void *, struct Data_func_ov019_022032e4_arg1 *, s32, int);
void ShowEditorCursorWidget(struct Data_func_ov019_02203568_arg0 *);

void OpenEditorChoiceGridPanel(struct Data_func_ov019_021ffe5c_arg0 *arg0, s32 arg1) {
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;

    if (arg1 == 0) {
        if ((arg0->field_2b7f0 == 0) && (arg0->field_2b7f1 == 0) && (arg0->field_2b7f2 == 0)) {
            goto block_8;
        }
switch (arg0->field_2b730) { case 0x17: arg0->field_2b814 = arg0->field_2b768; break; default: arg0->field_2b814 = -1U; break; }
    } else {
block_8:
        temp_r0 = arg0->field_2b730;
        switch (temp_r0) {
        case 0xA:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((arg0->field_2b7ec * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0xD, 4), 0U, 0xEU);
            break;
        case 0x15:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((s32) (&arg0->padding_0[0x770] + 0x2B000 + (arg0->field_2b7e8 * 8)), 6, 4), 0U, 0xEU);
            break;
        case 0x17:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((s32) (&arg0->padding_0[0x770] + 0x2B000 + (arg0->field_2b7e8 * 8)), 0xC, 4), 0U, 0xEU);
            break;
        case 0x23:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((arg0->field_2b7ec * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0xC, 4), 0U, 0xEU);
            break;
        case 0x2E:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((arg0->field_2b7ec * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 0x12, 4), 0U, 0xEU);
            break;
        case 0x30:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((arg0->field_2b7ec * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 8, 4), 0U, 0xEU);
            break;
        case 0x35:
            arg0->field_2b814 = ClampUnsigned_021e389c(ReadRuleBits((arg0->field_2b7ec * 0xC) + (s32) (&arg0->padding_0[0x7A0] + 0x2B000), 8, 4), 0U, 0xEU);
            break;
        case 0x42:
            arg0->field_2b814 = ReadRuleBits((s32) &(&arg0->padding_0[0x48] + 0x2B800)[arg0->field_2b7e8], 4, 4);
            break;
        }
    }
dispatch:
    ShowSlidingEditorControl_022032e4(arg0, (struct Data_func_ov019_022032e4_arg1 *) (&arg0->padding_0[0x1F8] + 0xA800), arg1, 1);
    SetControlVisibility((struct Data_SetControlVisibility_arg0 *) (&arg0->padding_0[0xAD0] + 0xA000), 0);
    temp_r0_2 = arg0->field_2b730;
    switch (temp_r0_2) {
    case 0xA:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x140092));
        break;
    case 0x15:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x14007C));
        break;
    case 0x17:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x140082));
        break;
    case 0x23:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x14006B));
        break;
    case 0x2E:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x140061));
        break;
    case 0x30:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x14005F));
        break;
    case 0x35:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x14005D));
        break;
    case 0x42:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, (struct Data_DrawEditorPromptBackground_arg1 *) (&arg0->padding_0[0x128] + 0x2400), (s32) GetMessageString(&gMessageBank, 0x14009A));
        break;
    }
    ResetEditorPanelControlVisibility((struct Data_func_ov019_021fc9c0_arg0 *) arg0);
    LoadTwoResources(&target_0220f170);
    LoadScreenTilemap(&target_021a0ad0, &target_0220f444, 0, 0);
    FillTilemapRange((struct Data_FillTilemapRange_arg0 *) &target_021a0b0c, 0U);
    temp_r0_3 = arg0->field_2b730;
    switch (temp_r0_3) {
    case 0xA:
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 1;
        UpdateObjectSelectorButtons((struct Data_func_ov019_021f8a94_arg0 *) arg0, 0, 1, 0, outgoing_0, outgoing_4, outgoing_8);
        LoadEditorBackgrounds((struct Data_func_ov019_021f168c_arg0 *) arg0, 0);
        break;
    case 0x0:
        outgoing_0 = 1;
        outgoing_4 = 1;
        outgoing_8 = 0;
        UpdateObjectSelectorButtons((struct Data_func_ov019_021f8a94_arg0 *) arg0, 0, 1, 1, outgoing_0, outgoing_4, outgoing_8);
        LoadEditorBackgrounds((struct Data_func_ov019_021f168c_arg0 *) arg0, 1);
        break;
    case 0x17:
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 0;
        UpdateObjectSelectorButtons((struct Data_func_ov019_021f8a94_arg0 *) arg0, 0, 1, 1, outgoing_0, outgoing_4, outgoing_8);
        LoadEditorBackgrounds((struct Data_func_ov019_021f168c_arg0 *) arg0, 0);
        break;
    case 0x42:
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 0;
        UpdateObjectSelectorButtons((struct Data_func_ov019_021f8a94_arg0 *) arg0, 0, 1, 1, outgoing_0, outgoing_4, outgoing_8);
        LoadTwoResources(&target_0220f170);
        LoadBackgroundDefault(&target_021a0a6c, 0x34, &target_0220f31c, 0);
        LoadBackgroundDefault(&target_021a0a6c, 0x18, &target_0220f328, 0);
        break;
    default:
        outgoing_0 = 1;
        outgoing_4 = 0;
        outgoing_8 = 0;
        UpdateObjectSelectorButtons((struct Data_func_ov019_021f8a94_arg0 *) arg0, 0, 1, 0, outgoing_0, outgoing_4, outgoing_8);
        LoadEditorBackgrounds((struct Data_func_ov019_021f168c_arg0 *) arg0, 0);
        break;
    }
    ShowEditorCursorWidget((struct Data_func_ov019_02203568_arg0 *) arg0);
    HideInactiveEditorPanel((struct Data_func_ov019_021e9ca4_arg0 *) arg0);
}
