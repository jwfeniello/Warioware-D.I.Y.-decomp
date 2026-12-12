/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSceneFlagAndSetPos ov012_021e6190_usa_point_update
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ecd00;

void ClearSceneFlagAndSetPos(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r2;

    VOL_FIELD(arg0, s8 *, 0x1E818) = 0;
    VOL_FIELD(arg0, s32 *, 0x44D0) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0xF8);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0xFC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4520)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
}
