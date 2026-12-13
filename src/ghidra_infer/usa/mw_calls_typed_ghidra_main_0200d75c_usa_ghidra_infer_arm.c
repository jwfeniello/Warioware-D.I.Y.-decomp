/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushShownMotionKeyframe main_0200d75c_usa_ghidra_infer
#define PushAnimationKeyframe target_0200d7bc
/* NAMES END */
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
