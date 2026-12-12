/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransitionAndSetCursor_021e0ae0 ov020_021e0ae0_usa_point_update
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

void StartTransitionAndSetCursor_021e0ae0(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    VOL_FIELD(arg1, s32 *, 0xC) = 0;
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg1, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e77e0, s32 *, 0x90);
        point.y = VOL_FIELD(&target_021e77e0, s32 *, 0x94) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg1, s32 *, 0xB4)) = point;
    }
}
