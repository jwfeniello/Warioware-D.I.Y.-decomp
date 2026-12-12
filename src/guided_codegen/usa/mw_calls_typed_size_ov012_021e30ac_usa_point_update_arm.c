/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTilemapAndSetCursor ov012_021e30ac_usa_point_update
#define CopyTilemap target_02008fe0
#define RestartControlAnimation target_0200f274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021ecd00;
void CopyTilemap(void *, s32, s32, void *);
void RestartControlAnimation(void *, u16);

void CopyTilemapAndSetCursor(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    CopyTilemap(&target_021a0b20, 4, 4, arg0 + 0x276C);
    RestartControlAnimation(arg0 + 0x182EC, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x208);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x20C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x183A0)) = point;
    }
}
