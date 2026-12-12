/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenArrangementBarMenu ov018_021ef6a8_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define IsArrangementBarEditable target_021f7a8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0220a244;
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();
extern s32 target_021a2bfc;
extern s32 IsArrangementBarEditable();

void OpenArrangementBarMenu(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r3;

    if (IsArrangementBarEditable((s32) arg0, target_021a2bfc) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 3;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, var_r3, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1BC84), 2, 0x10, 8, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220a244, s32 *, 0x1F8);
        point.y = VOL_FIELD(&target_0220a244, s32 *, 0x1FC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BD38)) = point;
    }
}
