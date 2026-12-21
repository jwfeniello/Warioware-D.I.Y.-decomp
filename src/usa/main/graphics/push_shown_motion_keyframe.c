#include "wwdiy/widget.h"

extern void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                  short x, short y, unsigned char curve, unsigned char flags,
                                  short sound);

/* Adds a shown keyframe without a sound: offset (x, y) at `time`, then
 * `curve` to the next one. */
void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                              short x, short y, unsigned char curve)
{
  PushAnimationKeyframe(motion, time, animation, x, y, curve, MOTION_KEY_SHOWN, -1);
}
