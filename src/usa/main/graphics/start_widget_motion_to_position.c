#include "wwdiy/display.h"
#include "wwdiy/widget.h"

extern short GetDisplayObjectX(DisplayObject *object);
extern short GetDisplayObjectY(DisplayObject *object);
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

  fromX = GetDisplayObjectX(object);
  fromY = GetDisplayObjectY(object);
  object->x = 0;
  object->y = 0;
  SetMotionOffset(object, fromX, fromY);
  ClearMotion(WIDGET_MOTION(object));
  PushShownMotionKeyframe(WIDGET_MOTION(object), 0, -1, fromX, fromY, curve);
  PushShownMotionKeyframe(WIDGET_MOTION(object), start, -1, fromX, fromY, curve);
  PushShownMotionKeyframe(WIDGET_MOTION(object), end, -1, x, y, MOTION_CURVE_HOLD);
  PushShownMotionKeyframe(WIDGET_MOTION(object), end + 1, -1, x, y, MOTION_CURVE_HOLD);
}
