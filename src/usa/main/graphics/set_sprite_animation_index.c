#include "wwdiy/widget.h"
#include "wwdiy/decls/main_lib_nitro.h"

void NNS_G2dSetCellAnimationSequence();

/* Starts cell animation `sequence` of the image's bank; a negative number
 * hides the image. */
void SetSpriteAnimationIndex(SpriteImage *image, short sequence) {
    image->sequence = sequence;
    if (image->sequence < 0) {
        return;
    }
    NNS_G2dSetCellAnimationSequence(image->animation, NNS_G2dGetAnimSequenceByIdx(image->animations, (unsigned short)sequence));
    image->animationActive = 1;
}
