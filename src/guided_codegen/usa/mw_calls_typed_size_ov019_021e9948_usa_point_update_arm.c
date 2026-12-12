/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseEditorSubPanelAndRestoreControls ov019_021e9948_usa_point_update
#define ClearEditorActionHighlights target_021fd344
#define GetEditorModePanel target_022059e8
#define SetAnimationActive target_0200ee2c
#define SetEditorPanelInputDisabled target_021e31d0
#define InvalidateEditorListItems target_021fc764
#define CopyEditorRecordToSlot target_021fd4e8
#define SetupScrolledPanelSlideA target_02203014
#define ClearEditorControlsDirtyFlag target_022036c0
#define PositionEditorPanel_0220421c target_0220421c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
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
struct Data_func_ov019_021e9948_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[16427];
    u8 field_4084;
    u8 padding_4085[367];
    u8 field_41f4;
    u8 padding_41f5[367];
    u8 field_4364;
    u8 padding_4365[367];
    u8 field_44d4;
    u8 padding_44d5[160347];
    u32 field_2b730;
};
struct Data_func_ov019_021fc764_arg0 {
    u8 padding_0[72876];
    u8 field_11cac;
    u8 padding_11cad[2791];
    u8 field_12794;
    u8 padding_12795[102595];
    u32 field_2b858;
    u32 field_2b85c;
};
struct Data_func_ov019_021fd344_arg0 {
    u8 padding_0[60892];
    u8 field_eddc;
    u8 padding_eddd[367];
    u8 field_ef4c;
    u8 padding_ef4d[367];
    u8 field_f0bc;
};
struct Data_func_ov019_021fd4e8_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u32 field_2b76c;
};
struct Data_func_ov019_02203014_arg0 {
    u8 padding_0[178268];
    u32 field_2b85c;
};
struct Data_func_ov019_02203014_arg1 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_func_ov019_0220421c_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
struct Data_func_ov019_022059e8_arg0 {
    u8 padding_0[177968];
    u32 field_2b730;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0220b5e0;
u32 ClearEditorActionHighlights();
void * GetEditorModePanel();
void SetAnimationActive();
void SetEditorPanelInputDisabled();
void InvalidateEditorListItems();
void CopyEditorRecordToSlot();
void SetupScrolledPanelSlideA();
void ClearEditorControlsDirtyFlag();
void PositionEditorPanel_0220421c();

void CloseEditorSubPanelAndRestoreControls(struct Data_func_ov019_021e9948_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    struct Data_func_ov019_02203014_arg1 *temp_r0;
    u32 temp_r0_2;

    SetEditorPanelInputDisabled((struct Data_func_ov019_021e31d0_arg0 *) arg0, 0);
    CopyEditorRecordToSlot((struct Data_func_ov019_021fd4e8_arg0 *) arg0);
    arg0->field_58 |= 0x80;
    temp_r0 = GetEditorModePanel((struct Data_func_ov019_022059e8_arg0 *) arg0);
    if (temp_r0 != NULL) {
        SetupScrolledPanelSlideA((struct Data_func_ov019_02203014_arg0 *) arg0, temp_r0);
        {
            struct Point { s32 x, y; } point;
            point.x = M2C_FIELD(&target_0220b5e0, u32 *, 0x650);
            point.y = M2C_FIELD(&target_0220b5e0, s32 *, 0x654) - 0x70;
            *(struct Point *)&(temp_r0->field_b4) = point;
        }
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_59[0x2B] + 0xC00), 0);
    PositionEditorPanel_0220421c((struct Data_func_ov019_0220421c_arg0 *) arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    if (arg0->field_2b730 != 0x44) {
        ClearEditorActionHighlights((struct Data_func_ov019_021fd344_arg0 *) arg0);
    }
    arg0->field_4084 &= ~1;
    arg0->field_41f4 &= ~1;
    arg0->field_4364 &= ~1;
    arg0->field_44d4 &= ~1;
    ClearEditorControlsDirtyFlag(arg0);
    InvalidateEditorListItems((struct Data_func_ov019_021fc764_arg0 *) arg0);
}
