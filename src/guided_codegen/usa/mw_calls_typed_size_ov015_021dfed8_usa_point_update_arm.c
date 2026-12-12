/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursorI ov015_021dfed8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e3040;
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void ActivateButtonAndResetCursorI(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x1606C, 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, s32 *, 0x50);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x54) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x16120)) = point;
    }
}
