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
#include "wwdiy/microgame_maker.h"

/* The callback is read through volatile accesses: plain reads compile to
 * a different instruction order. */
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK gMakerCallbacks;
void CopyTilemap(void *, s32, s32, void *);
void RestartControlAnimation(void *, u16);

/* Callback table entry 65 (byte offset 0x208). */
#define CALLBACK_ENTRY (65 * 8)

/* Copies tilemap276C to sub BG0 and runs the length picker's animation
 * for 30 frames, with callback 65 at its end. */
void CopyTilemapAndSetCursor(MicrogameMaker *scene) {
    CopyTilemap(&gSubBg0, 4, 4, &scene->tilemap276C);
    RestartControlAnimation(&scene->lengthPicker, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY);
        point.y = VOL_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&(VOL_FIELD(&scene->lengthPicker.done, s32 *, 0)) = point;
    }
}
