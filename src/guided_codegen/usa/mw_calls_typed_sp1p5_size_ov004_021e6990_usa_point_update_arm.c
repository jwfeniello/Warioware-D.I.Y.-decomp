/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021e6990 ov004_021e6990_usa_point_update
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021eb480;
extern s32 ShowControlWithParams();

void StartFadeAndSetCursor_021e6990(void *arg0) {
    s8 outgoing_0;

    VOL_FIELD(arg0, s32 *, 0x23AA8) = 0x20;
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021eb480, s32 *, 0x338);
        point.y = VOL_FIELD(&target_021eb480, s32 *, 0x33C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
    }
}
