#include "wwdiy/display.h"

void PushShownMotionKeyframe();            /* (motion, time, animation, x, y, curve) */
void ClearMotion();
void SetMotionOffset();
short GetDisplayObjectX();                      /* x + motionX */
short GetDisplayObjectY();

/* Older version, not used by the build (the current one is in
 * src/usa/main/graphics/motion_position_slide.c): makes the place the motion has brought
 * the object to its position and ends the motion. */
void MoveMotionIntoPosition(DisplayObject *object) {
    short y;

    y = GetDisplayObjectY();
    object->x = GetDisplayObjectX(object);
    object->y = y;
    SetMotionOffset(object, 0, 0);
    ClearMotion(object->motion);
}

/* Older version, not used by the build (current one: see above): the reverse,
 * the position becomes the motion's offset and x and y are 0. */
void MovePositionIntoMotion(DisplayObject *object) {
    short x;

    x = GetDisplayObjectX();
    SetMotionOffset(object, x, GetDisplayObjectY(object));
    object->x = 0;
    object->y = 0;
    ClearMotion(object->motion);
}

/* Moves an object from where it is to (x, y) in `frames` frames, with the
 * given curve (enum MotionCurve of wwdiy/widget.h). The motion is the whole
 * position then: object->x and y are 0. */
void MoveDisplayObjectTo(DisplayObject *object, short x, int y, unsigned short frames, unsigned char curve) {
    short fromY;
    short fromX;

    fromX = GetDisplayObjectX();                /* (object), still in its register */
    fromY = GetDisplayObjectY(object);
    object->x = 0;
    object->y = 0;
    SetMotionOffset(object, fromX, fromY);
    ClearMotion(object->motion);
    PushShownMotionKeyframe(object->motion, 0, -1, fromX, (int)fromY, (int)curve);
    PushShownMotionKeyframe(object->motion, frames, -1, x, y, 0);
    PushShownMotionKeyframe(object->motion, (unsigned short)(frames + 1), -1, x, y, 0);
}
