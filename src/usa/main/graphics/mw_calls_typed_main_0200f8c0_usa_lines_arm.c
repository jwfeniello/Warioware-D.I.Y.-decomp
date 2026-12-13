/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionSequence main_0200f8c0_usa_lines
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern void PushMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                              short x, short y, unsigned char curve, unsigned char flags);
extern void ClearMotion(WidgetMotion *motion);

/* Replaces the object's motion with one that does not move: shown at frame
 * 0, hidden and locked from frame 1 to frame 18. Set to play backwards, so
 * it waits at its start (shown); played forwards it hides the object after
 * a frame and ends at frame 18. The last three arguments are not used. */
void StartWidgetMotionSequence(DisplayObject *object, int unused1, int unused2, int unused3)
{
  ClearMotion(WIDGET_MOTION(object));
  PushMotionKeyframe(WIDGET_MOTION(object), 0, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
  PushMotionKeyframe(WIDGET_MOTION(object), 1, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
  PushMotionKeyframe(WIDGET_MOTION(object), 18, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
  WIDGET_MOTION(object)->control.reverse = 1;
}
