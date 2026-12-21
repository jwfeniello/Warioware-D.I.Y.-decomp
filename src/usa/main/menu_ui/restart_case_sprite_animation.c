#include "wwdiy/menu_ui.h"

void PushMotionKeyframe();
void ClearMotion();

/* Restarts the animation of one of the case's sprites with a motion of a
 * single keyframe, whose last value is `animation`: probably the NANR
 * animation to play. Nothing without a sprite. */
void RestartCaseSpriteAnimation(CreationCase *box, MenuSprite *sprite, int animation) {
    if (sprite != 0) {
        ClearMotion(sprite->motion);
        PushMotionKeyframe(sprite->motion, 0U, -1U, 0, 0, 0, (int)(unsigned char)animation);
    }
}
