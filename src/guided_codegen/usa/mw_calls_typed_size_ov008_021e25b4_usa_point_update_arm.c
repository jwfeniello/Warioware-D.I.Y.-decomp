/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlSpriteAndPosition ov008_021e25b4_usa_point_update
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

extern M2C_UNK target_021e5540;
void SetSpriteAnimationIndex(void *, s16);
void RestartControlAnimation(void *, u16);

void SetControlSpriteAndPosition(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    SetSpriteAnimationIndex(arg0 + 0x25894, 0x79);
    RestartControlAnimation(arg0 + 0x2593C, 0xFU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5540, s32 *, 0xB0);
        point.y = VOL_FIELD(&target_021e5540, s32 *, 0xB4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x259F0)) = point;
    }
}
