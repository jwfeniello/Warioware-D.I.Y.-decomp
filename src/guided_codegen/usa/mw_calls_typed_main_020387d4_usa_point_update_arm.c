/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferPromptControls main_020387d4_usa_point_update
#define SetControlVisibility target_0200ea20
#define gSceneSteps target_020c1478
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gSceneSteps;
extern s32 SetControlVisibility();

void HideTransferPromptControls(s32 arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r0_2;
    void *temp_r0;

    temp_r0 = M2C_FIELD(arg0, void **, 0x150);
    if (temp_r0 != NULL) {
        SetControlVisibility(temp_r0, 0);
    }
    SetControlVisibility(arg0 + 0x554, 0);
    SetControlVisibility(arg0 + 0x6C4, 0);
    SetControlVisibility(arg0 + 0x9A4, 0);
    SetControlVisibility(arg0 + 0x274, 0);
    SetControlVisibility(arg0 + 0x3E4, 0);
    SetControlVisibility(arg0 + 0xB14, 0);
    M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&gSceneSteps, s32 *, 0x38);
        point.y = M2C_FIELD(&gSceneSteps, s32 *, 0x3C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x1F8)) = point;
    }
}
