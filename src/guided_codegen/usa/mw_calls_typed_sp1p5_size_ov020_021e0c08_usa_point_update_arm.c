/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursorJ ov020_021e0c08_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e77e0;
extern s32 RestartControlAnimation();
extern s32 ActivateButtonAndPlaySound();

void ActivateButtonAndResetCursorJ(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg0, s32 *, 0x6C90) = 0;
    RestartControlAnimation(arg0 + 0x6C84, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e77e0, s32 *, 0x28);
        point.y = VOL_FIELD(&target_021e77e0, s32 *, 0x2C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x6D38)) = point;
    }
}
