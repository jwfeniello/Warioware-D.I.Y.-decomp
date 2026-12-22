#include "wwdiy/widget.h"
#include "wwdiy/decls/main_lib_nitro.h"


/* Advances an image's cell animation by `ticks` (20.12 frames); nothing
 * when it shows a single cell. */
void TickSpriteImage(SpriteImage *image, int ticks) {
    if (image->animations != 0) {
        NNS_G2dTickCellAnimation(image->animation, ticks);
    }
}
