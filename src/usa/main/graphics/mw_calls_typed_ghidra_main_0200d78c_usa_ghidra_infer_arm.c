/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushMotionKeyframe main_0200d78c_usa_ghidra_infer
#define PushAnimationKeyframe target_0200d7bc
/* NAMES END */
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
