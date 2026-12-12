/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneFadeAndSetCursor ov011_021e05f8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define UpdateAnimationTimer target_0200d814
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_020ca010;
extern M2C_UNK target_021e5b20;
void ResetMenuSoundState(void *, s32);
void UpdateAnimationTimer(void *);
void ShowControlWithParams(void *, s32, s32, s32, u8);

void StartSceneFadeAndSetCursor(void *arg0, s32 arg1) {
    u8 outgoing_0;

    UpdateAnimationTimer(arg1 + 0x24);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x146B4, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5b20, s32 *, 0x48);
        point.y = VOL_FIELD(&target_021e5b20, s32 *, 0x4C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x14768)) = point;
    }
}
