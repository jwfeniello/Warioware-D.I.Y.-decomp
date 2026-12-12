/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorListPanel ov019_021fde10_usa_menu_arguments
#define SetAnimationActive target_0200ee2c
#define GetMessageString target_0200c3cc
#define DrawEditorPromptBackground target_02038ca0
#define ShowSlidingEditorControl_022033b4 target_022033b4
#define GetEditorToolbarOffset target_02203634
#define IsSceneEnabled target_02039dbc
#define SeekControlAnimationToEnd target_0200e360
#define ApplySpriteIfEnabled target_02005b84
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorTimelineTilemapA_021f82e4 target_021f82e4
#define RefreshEditorRecordButtons target_021fae68
#define RefreshEditorListEntryButtons target_021fd060
#define PositionEditorPanel_0220421c target_0220421c
#define SetEditorInputMode1 target_022043bc
#define SetEditorInputMode2 target_02204418
#define CountActiveMicrogameObjects target_020313b4
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SetControlVisibility target_0200ea20
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define PositionEditorList target_02203818
#define ActivateEditorPanel_02203ea0 target_02203ea0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_SeekControlAnimationToEnd_arg0 {
    u8 padding_0[60];
    s16 field_3c;
    u8 padding_3e[2];
    u8 field_40;
    u8 padding_41[7];
    u32 field_48;
    u8 padding_4c[12];
    u32 field_58;
    u8 padding_5c[72];
    u32 field_a4;
    s32 field_a8;
    u32 field_ac;
    s32 field_b0;
    u32 field_b4;
    s32 field_b8;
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
struct Data_SetAnimationCallback_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_DrawEditorPromptBackground_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
};
struct Data_func_ov019_021e31d0_arg0 {
    u8 padding_0[10768];
    u8 field_2a10;
    u8 padding_2a11[11255];
    u8 field_5608;
    u8 padding_5609[6319];
    u8 field_6eb8;
    u8 padding_6eb9[3375];
    u8 field_7be8;
    u8 padding_7be9[11823];
    u8 field_aa18;
    u8 padding_aa19[29319];
    u8 field_11ca0;
    u8 padding_11ca1[11103];
    u8 field_14800;
    u8 padding_14801[3159];
    u8 field_15458;
    u8 padding_15459[4999];
    u8 field_167e0;
    u8 padding_167e1[4263];
    u8 field_17888;
    u8 padding_17889[2055];
    u8 field_18090;
    u8 padding_18091[13479];
    u8 field_1b538;
    u8 padding_1b539[14543];
    u8 field_1ee08;
    u8 padding_1ee09[1879];
    u8 field_1f560;
    u8 padding_1f561[8287];
    u8 field_215c0;
};
struct Data_func_ov019_021f1b0c_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[56];
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u8 padding_2b7ec[7];
    u8 field_2b7f3;
    u8 padding_2b7f4[100];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f33e4_arg0 {
    u8 padding_0[9476];
    u32 field_2504;
    u8 padding_2508[116];
    u32 field_257c;
    u8 padding_2580[62122];
    u16 field_1182a;
    u8 padding_1182c[106244];
    u32 field_2b730;
    u8 padding_2b734[292];
    u32 field_2b858;
    u32 field_2b85c;
    s32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
};
struct Data_func_ov019_021f697c_arg0 {
    u8 padding_0[9636];
    u32 field_25a4;
    u32 field_25a8;
};
struct Data_func_ov019_021fae68_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
struct Data_func_ov019_021fbc8c_arg0 {
    u8 padding_0[12100];
    u8 field_2f44;
    u8 padding_2f45[60775];
    u8 field_11cac;
    u8 padding_11cad[47];
    u32 field_11cdc;
    u32 field_11ce0;
    u8 padding_11ce4[2356];
    u8 field_12618;
    u8 padding_12619[379];
    u8 field_12794;
    u8 padding_12795[3591];
    u32 field_1359c;
    u32 field_135a0;
    u32 field_135a4;
    u32 field_135a8;
    u8 padding_135ac[16];
    u32 field_135bc;
    u32 field_135c0;
    u32 field_135c4;
    u32 field_135c8;
    u8 padding_135cc[2160];
    u32 field_13e3c;
    u32 field_13e40;
    u32 field_13e44;
    u32 field_13e48;
    u8 padding_13e4c[16];
    u32 field_13e5c;
    u32 field_13e60;
    u32 field_13e64;
    u32 field_13e68;
    u8 padding_13e6c[96748];
    u32 field_2b858;
    u8 padding_2b85c[4];
    u32 field_2b860;
    u32 field_2b864;
    u32 field_2b868;
    u8 padding_2b86c[4];
    u32 field_2b870;
};
struct Data_func_ov019_021fd060_arg0 {
    u8 padding_0[178028];
    u32 field_2b76c;
    u8 padding_2b770[152];
    s32 field_2b808;
};
struct Data_func_ov019_021fde10_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[212];
    u32 field_2b808;
    u8 padding_2b80c[68];
    u32 field_2b850;
    u8 padding_2b854[4];
    u32 field_2b858;
    u32 field_2b85c;
};
struct Data_func_ov019_021fe0d0_arg0 {
    u8 padding_0[93448];
    u8 field_16d08;
    u8 padding_16d09[735];
    u8 field_16fe8;
    u8 padding_16fe9[83783];
    s32 field_2b730;
    u8 padding_2b734[180];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 field_2b7f0;
    u8 padding_2b7f1[1];
    u8 field_2b7f2;
    u8 padding_2b7f3[25];
    u32 field_2b80c;
    u8 padding_2b810[30];
    u16 field_2b82e;
    u16 field_2b830;
};
struct Data_func_ov019_021fe774_arg0 {
    u8 padding_0[177968];
    s32 field_2b730;
    u8 padding_2b734[184];
    u32 field_2b7ec;
};
struct Data_func_ov019_02202ad0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[12011];
    u8 field_2f44;
    u8 padding_2f45[4415];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
};
struct Data_func_ov019_022032e4_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_022033b4_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_022033b4_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_02203634_arg0 {
    u8 padding_0[178260];
    u8 field_2b854;
};
struct Data_func_ov019_02203818_arg0 {
    u8 padding_0[60508];
    u32 field_ec5c;
    u32 field_ec60;
    u8 padding_ec64[11206];
    u16 field_1182a;
    u8 padding_1182c[400];
    u32 field_119bc;
    u8 padding_119c0[580];
    u32 field_11c04;
    u8 padding_11c08[105256];
    u32 field_2b730;
    u8 padding_2b734[52];
    u32 field_2b768;
    u32 field_2b76c;
    u8 padding_2b770[120];
    u32 field_2b7e8;
    u32 field_2b7ec;
    u8 padding_2b7f0[3];
    u8 field_2b7f3;
    u8 padding_2b7f4[108];
    u32 field_2b860;
};
struct Data_func_ov019_02203ea0_arg0 {
    u8 padding_0[60508];
    u32 field_ec5c;
    u32 field_ec60;
    u8 padding_ec64[117496];
    u32 field_2b75c;
};
struct Data_func_ov019_0220421c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a2760;
s16 GetEditorToolbarOffset();
s32 CountActiveMicrogameObjects();
s32 IsSceneEnabled();
s32 target_021f1b0c();
s8 * GetMessageString();
u32 SeekControlAnimationToEnd();
u32 ReadRuleBits();
u32 ClampUnsigned_021e389c();
void ApplySpriteIfEnabled();
void SetControlVisibility();
void SetAnimationActive();
void SetAnimationCallback();
void MoveControlToControl();
void MoveWidgetToAbsolutePositionAlt();
void ConfigurePromptActions_02038290();
void SizePromptToText();
void DrawEditorPromptBackground();
void NNS_SndPlayerSetVolume();
void SetEditorPanelInputDisabled();
void target_021f33e4();
void LoadEditorPanelTiles_Surface25A0();
void LoadEditorTimelineTilemapA_021f82e4(void *);
void RefreshEditorRecordButtons();
void target_021fbc8c();
void ResetEditorPanelControlVisibility();
void RefreshEditorListEntryButtons();
void target_021fe774();
void ShowSlidingEditorControl_022032e4();
void ShowSlidingEditorControl_022033b4();
void PositionEditorList();
void ActivateEditorPanel_02203ea0();
void PositionEditorPanel_0220421c();
void SetEditorInputMode1(void *);
void SetEditorInputMode2(void *);

void OpenEditorListPanel(struct Data_func_ov019_021fde10_arg0 *arg0, s32 arg1) {
    u8 outgoing_0;
    s16 temp_r2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;

    arg0->field_58 |= 0x80;
    temp_r2 = GetEditorToolbarOffset((struct Data_func_ov019_02203634_arg0 *) arg0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt((struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *) (&arg0->padding_59[0x877] + 0xD000), 0x100, (s32) temp_r2, 8U, outgoing_0);
    SetAnimationCallback((struct Data_SetAnimationCallback_arg0 *) (&arg0->padding_59[0x877] + 0xD000), 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    PositionEditorPanel_0220421c((struct Data_func_ov019_0220421c_arg0 *) arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    temp_r0 = arg0->field_2b730;
    switch (temp_r0) {
    case 0xD:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, &arg0->padding_59[0xCF] + 0x2400, (s32) GetMessageString(&target_021a2760, 0x14008C));
        break;
    case 0x41:
        DrawEditorPromptBackground((struct Data_DrawEditorPromptBackground_arg0 *) arg0, &arg0->padding_59[0xCF] + 0x2400, (s32) GetMessageString(&target_021a2760, 0x14008D));
        break;
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x14F] + 0x2C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2BF] + 0x2C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x35F] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x23F] + 0x3800), 1);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->field_58 + 0x4000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x16F] + 0x4000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2DF] + 0x4000), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x4F] + 0x4400), 0);
    SeekControlAnimationToEnd((struct Data_SeekControlAnimationToEnd_arg0 *) (&arg0->field_58 + 0x4000));
    temp_r0_2 = arg0->field_2b730;
    switch (temp_r0_2) {
    case 0xD:
        target_021f1b0c((struct Data_func_ov019_021f1b0c_arg0 *) arg0, 0, 0x11, 1);
        break;
    case 0x41:
        target_021f33e4((struct Data_func_ov019_021f33e4_arg0 *) arg0, 0, 0x11, 1);
        break;
    }
    LoadEditorTimelineTilemapA_021f82e4(arg0);
    arg0->field_2b858 = arg0->field_2b850;
    arg0->field_2b85c = arg0->field_2b850;
    outgoing_0 = 0x11;
    LoadEditorPanelTiles_Surface25A0((struct Data_func_ov019_021f697c_arg0 *) arg0, 0x17, 1, (s32) arg0->field_2b858, (s32) outgoing_0);
    if (arg1 != 0) {
        SetEditorInputMode1(arg0);
        ShowSlidingEditorControl_022033b4((struct Data_func_ov019_022033b4_arg0 *) arg0, (struct Data_func_ov019_022033b4_arg1 *) (&arg0->padding_0[0x38] + 0x15400), arg1, 1);
    } else {
        SetEditorInputMode2(arg0);
        ShowSlidingEditorControl_022033b4((struct Data_func_ov019_022033b4_arg0 *) arg0, (struct Data_func_ov019_022033b4_arg1 *) (&arg0->padding_0[0x38] + 0x15400), arg1, 0);
    }
    target_021fbc8c((struct Data_func_ov019_021fbc8c_arg0 *) arg0, 0, 0);
    temp_r0_3 = arg0->field_2b730;
    switch (temp_r0_3) {
    case 0xD:
        RefreshEditorRecordButtons((struct Data_func_ov019_021fae68_arg0 *) arg0);
        break;
    case 0x41:
        RefreshEditorListEntryButtons((struct Data_func_ov019_021fd060_arg0 *) arg0);
        break;
    }
    MoveControlToControl(&arg0->padding_59[0x5F7] + 0x16000, (void *) ((arg0->field_2b808 * 0x170) + (s32) (&arg0->padding_59[0x4B7] + 0x15000)));
    if (arg0->field_2b730 != 0xD) {
        return;
    }
    if (IsSceneEnabled() == 0) {
        return;
    }
    ApplySpriteIfEnabled(&arg0->padding_59[0x18F] + 0x2800, 0x16B);
}
