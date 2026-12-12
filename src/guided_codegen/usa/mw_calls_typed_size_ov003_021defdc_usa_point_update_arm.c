/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCalendarCursorPosition ov003_021defdc_usa_point_update
#define SetMenuControlsVisibility target_020463c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021dfa00;
void SetMenuControlsVisibility(void *, s8, s16, s16);

void InitCalendarCursorPosition(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x493C) = (u8) (VOL_FIELD(arg0, u8 *, 0x493C) & ~4);
    SetMenuControlsVisibility(arg0 + 0x4874, 1, 8, -1);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021dfa00, s32 *, 0x10);
        point.y = VOL_FIELD(&target_021dfa00, s32 *, 0x14) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4928)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
}
