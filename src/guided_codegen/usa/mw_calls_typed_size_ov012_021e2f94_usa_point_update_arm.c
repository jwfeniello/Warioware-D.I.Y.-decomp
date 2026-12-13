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
#include "wwdiy/microgame_maker.h"

/* The callback is read through volatile accesses: plain reads compile to
 * a different instruction order. */
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK gMakerCallbacks;
void SetSpriteAnimationIndex(void *, s16);
void RestartControlAnimation(void *, u16);

#define PREVIEW_SPRITE_END 0xC8
/* Callback table entry 3 (byte offset 0x18). */
#define CALLBACK_ENTRY (3 * 8)

/* Shows the end sprite on both length previews and runs the length
 * picker's animation for 15 frames, with callback 3 at its end. */
void SetSceneSpritesAndCursor(MicrogameMaker *scene) {
    SetSpriteAnimationIndex(scene->shortPreview[0].image, PREVIEW_SPRITE_END);
    SetSpriteAnimationIndex(scene->longPreview[0].image, PREVIEW_SPRITE_END);
    RestartControlAnimation(&scene->lengthPicker, 0xFU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY);
        point.y = VOL_FIELD(&gMakerCallbacks, s32 *, CALLBACK_ENTRY + 4) - SCENE_CALLBACK_ADJUST;
        *(struct Point *)&(VOL_FIELD(&scene->lengthPicker.done, s32 *, 0)) = point;
    }
}
