/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwapPointerVectors main_0201147c_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimParams main_020118bc_usa_m2c_sweep_sp2p4_byte
#define ApplySpriteLayoutRecord main_02011920_usa_m2c_sweep_sp2p4_byte
#define SetEntryAnimation main_02011960_usa_m2c_sweep_sp2p4_byte
#define SetEntryAnimationIfChanged main_02011994_usa_m2c_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define SwapVectorSizes target_02001c0c
#define SwapVectorData target_02001c20
#define InitSpriteImageAnimation target_0200a9fc
#define SetSpriteAnimationIfChanged target_0200aa6c
#define ApplyDisplayLayout target_0200e4c8
/* NAMES END */
#include "wwdiy/display.h"

void SwapVectorSizes();
void SwapVectorData();
void InitSpriteImageAnimation();
void SetSpriteAnimationIndex();            /* (image, sequence) */
void SetSpriteAnimationIfChanged();              /* the same, unless it already plays */
void ApplyDisplayLayout();

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_main_usa_240_1_arm.c): swaps two child lists. */
void SwapPointerVectors(DisplayChildVector *a, DisplayChildVector *b) {
    SwapVectorSizes(&a->capacity, &b->capacity);
    SwapVectorData(&a->data, &b->data);
    SwapVectorSizes(&a->size, &b->size);
}

/* Gives a sprite its cell bank, its animation bank (0 for none) and the number
 * of its first character in OBJ VRAM. */
void SetSpriteAnimParams(DisplaySpriteControl *sprite, const void *cells, const void *animations, int character) {
    sprite->cells = cells;
    sprite->animations = animations;
    if (animations != 0) {
        InitSpriteImageAnimation(sprite->image);
        SetSpriteAnimationIndex(sprite->image, 0);
    }
    /* DISPLAY_OAM_CHAR_MASK as the bit-field code computes it. */
    sprite->attributes = (sprite->attributes & ~0x3FF) | (character & (-0x400U >> 22));
}

/* CSprite's APPLY_LAYOUT: besides what every display object takes from its
 * layout record, the screen it is on and its first animation. */
void ApplySpriteLayoutRecord(DisplaySpriteControl *sprite, DisplayLayout *record) {
    ApplyDisplayLayout();                  /* all three arguments, still in their registers */
    sprite->target = *(unsigned char *)&record->target | 8;  /* GRAPHICS_OBJ */
    SetSpriteAnimationIndex(sprite->image, (short)(record->animations[0] + sprite->animationBase));
}

/* Shows the animation the sprite's layout record has for `state`, plus
 * `offset`. */
void SetEntryAnimation(DisplaySpriteControl *sprite, int state, int offset) {
    SetSpriteAnimationIndex(sprite->image,
                            (short)(offset + (sprite->animationBase + sprite->object.layout->animations[state])));
}

/* The same, but an animation that already plays goes on. */
void SetEntryAnimationIfChanged(DisplaySpriteControl *sprite, int state, int offset) {
    SetSpriteAnimationIfChanged(sprite->image,
                          (short)(offset + (sprite->animationBase + sprite->object.layout->animations[state])));
}
