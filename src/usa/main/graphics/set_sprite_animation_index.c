#include "wwdiy/widget.h"

void NNS_G2dSetCellAnimationSequence();
unsigned short *NNS_G2dGetAnimSequenceByIdx();       /* sequence `n` of an animation bank */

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
