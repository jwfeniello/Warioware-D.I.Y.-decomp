/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuControlWithSoundMode5 ov004_021e8014_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021eb480;
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();

void ShowMenuControlWithSoundMode5(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    if (VOL_FIELD(arg0, s32 *, 0x2B44) == 0) {
        VOL_FIELD(arg0, s8 *, 0x23A9C) = 5;
        outgoing_0 = 0;
        ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
        outgoing_0 = 1;
        ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, (s8) outgoing_0);
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_021eb480, s32 *, 0x400);
            point.y = VOL_FIELD(&target_021eb480, s32 *, 0x404) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
        }
    }
}
