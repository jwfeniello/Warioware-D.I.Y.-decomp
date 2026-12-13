/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMotionDelay main_0200f274_usa_parameter_types
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                     short x, short y, unsigned char curve);
extern void ClearMotion(WidgetMotion *motion);

/* Replaces the object's motion with one that stands still for `frames`
 * frames: probably a timer, its end running the `done` callback. The last
 * two arguments are not used. */
void StartMotionDelay(DisplayObject *object, unsigned char frames, int unused2, int unused3)
{
  ClearMotion(WIDGET_MOTION(object));
  PushShownMotionKeyframe(WIDGET_MOTION(object), 0, -1, 0, 0, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(object), frames, -1, 0, 0, MOTION_CURVE_HOLD);
}
