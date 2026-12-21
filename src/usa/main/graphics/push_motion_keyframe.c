#include "wwdiy/widget.h"

extern void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                  short x, short y, unsigned char curve, unsigned char flags,
                                  short sound);

/* Adds a keyframe without a sound: offset (x, y) at `time`, `curve` to the
 * next one, MOTION_KEY_* `flags`. */
void PushMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                       short x, short y, unsigned char curve, unsigned char flags)
{
  PushAnimationKeyframe(motion, time, animation, x, y, curve, flags, -1);
}
