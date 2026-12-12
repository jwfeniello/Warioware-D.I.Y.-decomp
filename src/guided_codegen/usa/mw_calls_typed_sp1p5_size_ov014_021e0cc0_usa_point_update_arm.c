/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021e0cc0 ov014_021e0cc0_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021e2c00;
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

void StartFadeAndSetCursor_021e0cc0(void *arg0, s32 arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x69C4), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2c00, s32 *, 0xF0);
        point.y = VOL_FIELD(&target_021e2c00, s32 *, 0xF4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x6A78)) = point;
    }
}
