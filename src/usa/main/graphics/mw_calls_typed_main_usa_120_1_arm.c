/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickSpriteImage main_02009ecc_usa_typed
#define NNS_G2dTickCellAnimation target_02089b1c
/* NAMES END */
#include "wwdiy/widget.h"

void NNS_G2dTickCellAnimation(void *animation, int ticks);

/* Advances an image's cell animation by `ticks` (20.12 frames); nothing
 * when it shows a single cell. */
void TickSpriteImage(SpriteImage *image, int ticks) {
    if (image->animations != 0) {
        NNS_G2dTickCellAnimation(image->animation, ticks);
    }
}
