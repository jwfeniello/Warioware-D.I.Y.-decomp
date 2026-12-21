#include "wwdiy/center_exchange.h"
typedef unsigned char u8;

 StopSoundEffect();
 UpdateSpriteImageMatrix();
 SetSpriteAnimationIndex();
/* MenuSprite.image byte 0x17, bit 0: mirrored. */
#define IMAGE_MIRROR 0x17

/* Something went wrong while a product is on its way: the carrier stops and
 * lies there (animation 63). */
void StopDelivery(CenterScene *scene) {
    MenuSprite *carrier;

    if (scene->deliveryShown == 0) {
        return;
    }
    scene->deliveryFailed = 1;
    carrier = &scene->topSprites[CENTER_TOP_CARRIER];
    if (((unsigned int) (carrier->flags << 0x1C) >> 0x1F) != 0) {
        carrier->image[IMAGE_MIRROR] = (u8) ((carrier->image[IMAGE_MIRROR] & ~1) | 1);
        SetSpriteAnimationIndex(carrier->image, 0x3F);
        UpdateSpriteImageMatrix(carrier->image);
    }
    StopSoundEffect(scene->soundB, 0xF);
}
