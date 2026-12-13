/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMotionBob main_0200d91c_usa_calls
#define PushAnimationKeyframe target_0200d7bc
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/widget.h"

extern void PushAnimationKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                  short x, short y, unsigned char curve, unsigned char flags,
                                  short sound);
/* The same function under a second link name, which the build needs for
 * the second call (with one name the relocations differ). */
extern void target_0200d7bc_a8(WidgetMotion *motion, unsigned short time, short animation,
                               short x, short y, unsigned char curve, unsigned char flags,
                               short sound);
extern void ClearMotion(WidgetMotion *motion);

/* Replaces a motion with a looping bob of `height` pixels: up by
 * `height` at frame 8, back at 16, down at 24, back at 32, moving
 * fastest through the middle and slowest at the turns. */
void SetMotionBob(WidgetMotion *motion, short height)
{
  ClearMotion(motion);
  PushAnimationKeyframe(motion, 0, -1, 0, 0, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, -1);
  target_0200d7bc_a8(motion, 8, -1, 0, -height, MOTION_CURVE_EASE_IN, MOTION_KEY_SHOWN, -1);
  PushAnimationKeyframe(motion, 16, -1, 0, 0, MOTION_CURVE_EASE_OUT, MOTION_KEY_SHOWN, -1);
  PushAnimationKeyframe(motion, 24, -1, 0, height, MOTION_CURVE_EASE_IN, MOTION_KEY_SHOWN, -1);
  PushAnimationKeyframe(motion, 32, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN, -1);
  *(unsigned char *)&motion->control |= MOTION_LOOP;
}
