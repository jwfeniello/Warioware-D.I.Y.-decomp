/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSaveRestorePrompt ov013_021e13d8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021e3440;
void ResetMenuSoundState(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);

void ShowSaveRestorePrompt(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r0;
    void *temp_r1;

    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0xC690, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e3440, s32 *, 0x40);
        point.y = M2C_FIELD(&target_021e3440, s32 *, 0x44) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xC744)) = point;
    }
    temp_r1 = VOL_FIELD(arg0, void **, 0x10);
    temp_r0 = VOL_FIELD(temp_r1, s32 *, 0x6C) - 1;
    if (temp_r0 >= 0) {
        var_r0 = VOL_FIELD((temp_r1 + (temp_r0 * 4)), s32 *, 0x4C);
    } else {
        var_r0 = -1;
    }
    if (var_r0 != 3) {
        ResetMenuSoundState(&target_020ca010, 0x10);
    }
    VOL_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}
