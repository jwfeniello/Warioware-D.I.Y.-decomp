/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleGraphicsEditorButtonRestart_021f9944 ov017_021f9944_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_02205524;
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 RestartControlAnimation();
extern s32 ActivateButtonAndPlaySound();
extern s32 target_021a2ba0;

void HandleGraphicsEditorButtonRestart_021f9944(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    target_021a2ba0 = VOL_FIELD(arg0, s32 *, 0xFBD0);
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x277C) = (u8) (VOL_FIELD(arg0, u8 *, 0x277C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x28EC) = (u8) (VOL_FIELD(arg0, u8 *, 0x28EC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2BCC) = (u8) (VOL_FIELD(arg0, u8 *, 0x2BCC) & ~1);
    VOL_FIELD(arg0, u8 *, 0x2D3C) = (u8) (VOL_FIELD(arg0, u8 *, 0x2D3C) & ~1);
    VOL_FIELD(arg0, u8 *, 0x318C) = (u8) ((VOL_FIELD(arg0, u8 *, 0x318C) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x32FC) = (u8) ((VOL_FIELD(arg0, u8 *, 0x32FC) & ~1) | 1);
    VOL_FIELD(arg0, u8 *, 0x346C) = (u8) (VOL_FIELD(arg0, u8 *, 0x346C) & ~1);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xA918, 0x48, 0, 8U, (u8) outgoing_0);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02205524, s32 *, 0x238);
        point.y = VOL_FIELD(&target_02205524, s32 *, 0x23C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
