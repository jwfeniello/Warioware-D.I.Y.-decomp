/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleTransferPanelLayout ov005_021fd248_usa_point_update
#define DrawMenuEntryBarChart target_02041490
#define LayoutMenuPanelByMode target_02041bbc
#define StartWidgetFadeOutAnimation target_02042694
#define SetField2AC target_02042c20
#define SetTransferSelectionPreview target_02201e48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define NULL 0

struct Data_ClearSaveRecordIfEnabled_arg1 {
    u8 padding_0[165];
    u8 field_a5;
};
struct Data_StartWidgetFadeOutAnimation_arg0 {
    u8 padding_0[92];
    u32 field_5c;
    u32 field_60;
    u8 padding_64[80];
    u32 field_b4;
    u32 field_b8;
};
struct Data_SetField2AC_arg0 {
    u8 padding_0[684];
    u32 field_2ac;
};
struct Data_func_ov005_021fd248_arg0 {
    u8 padding_0[9719];
    u8 field_25f7;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_02204fa0;
extern struct Data_ClearSaveRecordIfEnabled_arg1 target_021a5d24;
void DrawMenuEntryBarChart(void *, M2C_UNK *, M2C_UNK *, s32);
void LayoutMenuPanelByMode(void *, u32);
void StartWidgetFadeOutAnimation(struct Data_StartWidgetFadeOutAnimation_arg0 *);
void SetField2AC(struct Data_SetField2AC_arg0 *, void *);
void SetTransferSelectionPreview(void *, s32, s32, u32);

void ToggleTransferPanelLayout(struct Data_func_ov005_021fd248_arg0 *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;
    u8 *var_r1;

    if (arg0->field_25f7 != 0) {
        if (arg0->padding_0[0x25AB] != 0) {
            var_r1 = &arg0->padding_0[0xE8] + 0x26000;
        } else {
            var_r1 = NULL;
        }
        SetField2AC((struct Data_SetField2AC_arg0 *) (&arg0->padding_0[0x3DC] + 0x22800), var_r1);
        DrawMenuEntryBarChart(&arg0->padding_0[0x3DC] + 0x22800, (s32 *) &target_021a5d24, VOL_FIELD(arg0, s32 **, 0x22BD4), VOL_FIELD(arg0, s32 *, 0x22B84));
        LayoutMenuPanelByMode(&arg0->padding_0[0x3DC] + 0x22800, (u32) arg0->field_25f7);
        StartWidgetFadeOutAnimation((struct Data_StartWidgetFadeOutAnimation_arg0 *) (&arg0->padding_0[0x3DC] + 0x22800));
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_02204fa0, s32 *, 0x5E0);
            point.y = VOL_FIELD(&target_02204fa0, s32 *, 0x5E4) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22E90)) = point;
        }
        return;
    }
    SetTransferSelectionPreview(arg0, 1, 0, 0U);
}
