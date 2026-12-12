/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectOnTouch ov019_021e845c_usa_coordinate_fields
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define HideEditorPanelWithMotion target_02039864
#define ResetEditorIdleTimer target_02039d3c
#define RefreshEditorObjectToolbar target_021fd5b0
#define ShowEditorCursorWidget target_02203568
#define PositionEditorPanel_02204278 target_02204278
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_GetTouchPosition_arg0 {
    u8 padding_0[2068];
    u32 field_814;
};
struct Data_HideEditorPanelWithMotion_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
};
struct Data_ResetEditorIdleTimer_arg0 {
    u8 padding_0[9408];
    u32 field_24c0;
};
struct Data_func_ov019_021e845c_arg0 {
    u8 padding_0[178024];
    u32 field_2b768;
    u8 padding_2b76c[168];
    u32 field_2b814;
    u8 padding_2b818[425];
    u8 field_2b9c1;
};
struct Data_func_ov019_021e845c_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov019_021fd5b0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[177879];
    u32 field_2b730;
    u8 padding_2b734[16];
    u32 field_2b744;
    u8 padding_2b748[204];
    u32 field_2b814;
};
struct Data_func_ov019_02203568_arg0 {
    u8 padding_0[55684];
    u32 field_d984;
    u32 field_d988;
};
struct Data_func_ov019_02204278_arg0 {
    u8 padding_0[60460];
    u8 field_ec2c;
    u8 padding_ec2d[135];
    u32 field_ecb4;
    u32 field_ecb8;
};
typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_0220b5e0;
extern struct Data_GetTouchPosition_arg0 target_020c97d8;
u16 * GetTouchPosition();
void PlaySoundEffect();
void HideEditorPanelWithMotion();
void ResetEditorIdleTimer();
void RefreshEditorObjectToolbar();
void ShowEditorCursorWidget();
void PositionEditorPanel_02204278();

void SelectEditorObjectOnTouch(struct Data_func_ov019_021e845c_arg0 *arg0, struct Data_func_ov019_021e845c_arg1 *arg1) {
    Copy2 local_0_2;

    u8 temp_r2;

    if ((arg0->field_2b9c1 != 0) && (arg0->field_2b814 != arg1->field_bc)) {
        if (((u32) *GetTouchPosition(&target_020c97d8) >= 0x20U) && ((u32) *GetTouchPosition(&target_020c97d8) < 0xE0U) && ((u32) M2C_FIELD(GetTouchPosition(&target_020c97d8), u16 *, 2) >= 0x20U) && ((u32) M2C_FIELD(GetTouchPosition(&target_020c97d8), u16 *, 2) < 0xA0U)) {
            temp_r2 = arg1->field_bc;
            arg0->field_2b768 = (u32) temp_r2;
            arg0->field_2b814 = (u32) temp_r2;
            ShowEditorCursorWidget((struct Data_func_ov019_02203568_arg0 *) arg0);
            local_0_2 = M2C_FIELD(&target_0220b5e0, const Copy2 *, 0x330);
            local_0_2.word[1] -= 0x70;
            PositionEditorPanel_02204278((struct Data_func_ov019_02204278_arg0 *) arg0, local_0_2);
            HideEditorPanelWithMotion((struct Data_HideEditorPanelWithMotion_arg0 *) arg0);
            RefreshEditorObjectToolbar((struct Data_func_ov019_021fd5b0_arg0 *) arg0, 0, 0, 0);
            PlaySoundEffect(&arg0->padding_0[0x1D8] + 0x2800, 0xE);
            ResetEditorIdleTimer((struct Data_ResetEditorIdleTimer_arg0 *) arg0);
        }
    }
}
