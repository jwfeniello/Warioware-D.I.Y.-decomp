/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveDisplayObjectBy main_0200efac_usa_calls
#define PushShownMotionKeyframe target_0200d75c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern short GetAbsoluteX(DisplayObject *object);
extern short GetAbsoluteY(DisplayObject *object);
extern void PushShownMotionKeyframe(WidgetMotion *motion, unsigned short time, short animation,
                                     short x, short y, unsigned char curve);
extern void ClearMotion(WidgetMotion *motion);
extern void SetMotionOffset(DisplayObject *object, short x, short y);

/* Moves an object by (dx, dy) over `frames` frames along `curve`: its
 * position (x, y plus the motion offset) moves into the motion offset,
 * x and y become 0, and the motion is replaced by keyframes from there to
 * the new position. */
void MoveDisplayObjectBy(DisplayObject *object, int dx, int dy, unsigned short frames,
                                  unsigned char curve)
{
  short toX;
  short toY;
  short fromX;
  short fromY;

  fromX = GetAbsoluteX(object);
  fromY = GetAbsoluteY(object);
  toX = fromX + dx;
  toY = fromY + dy;
  object->x = 0;
  object->y = 0;
  SetMotionOffset(object, fromX, fromY);
  ClearMotion(WIDGET_MOTION(object));
  PushShownMotionKeyframe(WIDGET_MOTION(object), 0, -1, fromX, fromY, curve);
  PushShownMotionKeyframe(WIDGET_MOTION(object), frames, -1, toX, toY, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(object), frames + 1, -1, toX, toY, MOTION_CURVE_HOLD);
}
