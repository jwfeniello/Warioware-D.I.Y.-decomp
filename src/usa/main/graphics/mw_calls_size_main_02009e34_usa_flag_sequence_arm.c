/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSpriteImage main_02009e34_usa_flag_sequence
/* NAMES END */
#include "wwdiy/widget.h"

/* Puts a sprite image in its initial state: no cell, bank or animation,
 * at (0, 0), full size, no rotation, not affine, double size on, no
 * attribute adjustments. Each attribute field is cleared on its own. */
void InitSpriteImage(SpriteImage *image) {
    image->cell = SPRITE_IMAGE_NONE;
    image->x = 0;
    image->y = 0;
    image->scaleX = SPRITE_SCALE_ONE;
    image->scaleY = SPRITE_SCALE_ONE;
    image->rotation = 0;
    image->priority = 0;
    image->affine = 0;
    image->doubleSize = 1;
    image->attributes &= ~TILE_INDEX_MASK;   /* tile number */
    image->attributes &= ~0xC00;             /* priority */
    image->attributes &= ~TILE_PALETTE_MASK; /* palette */
    image->attributes0 &= ~3;                /* size */
    image->attributes0 &= ~0xC;              /* OBJ mode */
    image->cells = 0;
    image->animations = 0;
    image->sequence = SPRITE_IMAGE_NONE;
    image->screenGap = 0;
}
