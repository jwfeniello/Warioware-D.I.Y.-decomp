/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreationTabButtonHandler ov012_021e4314_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ecd00;
extern s32 SetAnimationActive();
extern s32 RestartControlAnimation();
extern s32 SetEntryAnimation();
extern s32 ActivateButtonAndPlaySound();

void CreationTabButtonHandler(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    SetEntryAnimation(arg0 + 0x1800C, 0, VOL_FIELD(arg0, s32 *, 0x1E824));
    SetAnimationActive(arg0 + 0x18AF4, 0);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x3B8);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x3BC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
