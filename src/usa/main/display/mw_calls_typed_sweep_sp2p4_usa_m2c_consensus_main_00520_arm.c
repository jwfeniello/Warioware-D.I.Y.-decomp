/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SyncSpriteAffinePosition main_02011798_usa_m2c_consensus_sweep_sp2p4_byte
#define ComputeSpriteAffinePosition target_02009f0c
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

void ComputeSpriteAffinePosition(void *, short);  /* enters the image's OAM entries */

#define FIXED(pixels) ((pixels) << 12)

/* CSprite's DRAW: while it and its motion are visible, puts its image at its
 * place on the screen and draws it on the screens of `target`. */
void SyncSpriteAffinePosition(DisplaySpriteControl *sprite) {
    if (sprite->object.flags.visible == 0) {
        return;
    }
    if (sprite->object.motionFlags.shown == 0) {
        return;
    }
    SPRITE_IMAGE(sprite)->x = FIXED(sprite->object.screenX);
    SPRITE_IMAGE(sprite)->y = FIXED(sprite->object.screenY);
    ComputeSpriteAffinePosition(sprite->image, sprite->target);
}
