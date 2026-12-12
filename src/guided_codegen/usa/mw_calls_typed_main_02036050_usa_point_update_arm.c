/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferIconsAndSetPos_150 main_02036050_usa_point_update
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c1478;

void HideTransferIconsAndSetPos_150(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x574) = (u8) (VOL_FIELD(arg0, u8 *, 0x574) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x6E4) = (u8) (VOL_FIELD(arg0, u8 *, 0x6E4) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x854) = (u8) (VOL_FIELD(arg0, u8 *, 0x854) | 0x80);
    VOL_FIELD(arg0, s32 *, 0x1A8) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_020c1478, s32 *, 0x150);
        point.y = VOL_FIELD(&target_020c1478, s32 *, 0x154) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1F8)) = point;
    }
}
