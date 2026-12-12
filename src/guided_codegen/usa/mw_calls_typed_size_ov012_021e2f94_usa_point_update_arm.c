/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneSpritesAndCursor ov012_021e2f94_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ecd00;
void SetSpriteAnimationIndex(void *, s16);
void RestartControlAnimation(void *, u16);

void SetSceneSpritesAndCursor(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    SetSpriteAnimationIndex(arg0 + 0x18E04, 0xC8);
    SetSpriteAnimationIndex(arg0 + 0x1AA2C, 0xC8);
    RestartControlAnimation(arg0 + 0x182EC, 0xFU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x18);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x1C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x183A0)) = point;
    }
}
