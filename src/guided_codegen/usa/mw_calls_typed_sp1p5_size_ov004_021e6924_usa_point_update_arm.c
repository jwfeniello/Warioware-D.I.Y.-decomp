/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_330 ov004_021e6924_usa_point_update
#define ShowControlWithParams target_02012198
#define HideTransferPromptControls target_020387d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_0219f010;
extern M2C_UNK target_021eb480;
extern s32 ShowControlWithParams();
extern s32 HideTransferPromptControls();

void StartFadeAndSetCursor_330(void *arg0) {
    s8 outgoing_0;

    HideTransferPromptControls();
    VOL_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0x330);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0x334) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
