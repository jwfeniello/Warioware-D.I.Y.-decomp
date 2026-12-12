/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorCursorWidget ov019_02203568_usa_point_update
#define GetEditorToolbarOffset target_02203634
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0220b5e0;
s16 GetEditorToolbarOffset(void *);
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);

void ShowEditorCursorWidget(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s16 temp_r2;
    s32 temp_r1;

    SetControlVisibility(arg0 + 0xD8D0, 1);
    temp_r2 = GetEditorToolbarOffset(arg0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD8D0, 0x100, (s32) temp_r2, 8U, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220b5e0, s32 *, 0x140);
        point.y = VOL_FIELD(&target_0220b5e0, s32 *, 0x144) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xD984)) = point;
    }
}
