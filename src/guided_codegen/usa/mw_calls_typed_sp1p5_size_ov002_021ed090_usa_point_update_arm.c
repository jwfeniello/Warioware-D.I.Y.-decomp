/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTimedCommandValue ov002_021ed090_usa_point_update
#define SetAnimationActive target_0200ee2c
#define DrawEditorTextFieldTiles target_020399c8
#define SetFieldBCClearFlag2 target_02043ad0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;
extern s32 SetAnimationActive();
extern s32 DrawEditorTextFieldTiles();
extern s32 SetFieldBCClearFlag2();

void SetTimedCommandValue(void *arg0, s8 arg1, u8 arg2) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    if (arg2 != 0) {
        DrawEditorTextFieldTiles(arg0 + 0x17900, (s32) arg1);
        return;
    }
    VOL_FIELD(arg0, s8 *, 0x179BC) = arg1;
    SetAnimationActive(arg0 + 0x17900, 1);
    SetFieldBCClearFlag2((s32) (arg0 + 0x23E8), 0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x430);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x434) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x179AC)) = point;
    }
}
