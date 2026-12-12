/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundItemEntryAnimation ov027_021e1030_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e2180;
extern s32 target_021e3368;
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);

void UpdateSoundItemEntryAnimation(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s16 temp_r4;
    s16 temp_r5;
    s32 temp_r1;

    temp_r5 = VOL_FIELD(&target_021e3368, s16 *, 0xC2);
    temp_r4 = VOL_FIELD(&target_021e3368, s16 *, 0xC4);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2C48, (s16) (temp_r5 - 0x40), (s32) temp_r4, 0x20U, outgoing_0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2DB8, temp_r5, (s32) temp_r4, 0x20U, outgoing_0);
    SetEntryAnimation(arg0 + 0x2DB8, 0, arg1 * 2);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2180, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e2180, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x2E6C)) = point;
    }
}
