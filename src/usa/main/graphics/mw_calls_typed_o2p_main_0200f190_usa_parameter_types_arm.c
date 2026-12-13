/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionToPosition main_0200f190_usa_parameter_types
#define PushShownMotionKeyframe target_0200d75c_a6
#define GetAbsoluteX target_0200eed4_a1
#define GetAbsoluteY target_0200eeec_a1
#define ClearMotion target_0200d814_a1
#define SetMotionOffset target_0200e560_a3
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern short GetAbsoluteX(DisplayObject *object);
extern short GetAbsoluteY(DisplayObject *object);
extern void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                     short x, short y, unsigned char curve);
extern void ClearMotion(WidgetMotion *motion);
extern void SetMotionOffset(DisplayObject *object, short x, short y);

/* Moves an object to (x, y): its position moves into the motion offset (x
 * and y fields become 0), it stays there until frame `start`, then goes to
 * (x, y) along `curve` by frame `end`. */
void StartWidgetMotionToPosition(DisplayObject *object, short x, short y,
                                 unsigned short start, unsigned short end, unsigned char curve)
{
  short fromX;
  short fromY;

  fromX = GetAbsoluteX(object);
  fromY = GetAbsoluteY(object);
  object->x = 0;
  object->y = 0;
  SetMotionOffset(object, fromX, fromY);
  ClearMotion(WIDGET_MOTION(object));
  PushShownMotionKeyframe(WIDGET_MOTION(object), 0, -1, fromX, fromY, curve);
  PushShownMotionKeyframe(WIDGET_MOTION(object), start, -1, fromX, fromY, curve);
  PushShownMotionKeyframe(WIDGET_MOTION(object), end, -1, x, y, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(object), end + 1, -1, x, y, MOTION_CURVE_HOLD);
}
