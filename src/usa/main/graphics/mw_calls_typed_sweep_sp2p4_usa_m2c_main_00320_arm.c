/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAnimationIndex main_0200aa2c_usa_m2c_sweep_sp2p4_byte
#define SetAnimationAndReset target_02089b04
#define GetArrayElement16 target_02088374
/* NAMES END */
#include "wwdiy/widget.h"

void SetAnimationAndReset();
unsigned short *GetArrayElement16();       /* sequence `n` of an animation bank */

/* Starts cell animation `sequence` of the image's bank; a negative number
 * hides the image. */
void SetSpriteAnimationIndex(SpriteImage *image, short sequence) {
    image->sequence = sequence;
    if (image->sequence < 0) {
        return;
    }
    SetAnimationAndReset(image->animation, GetArrayElement16(image->animations, (unsigned short)sequence));
    image->animationActive = 1;
}
