/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveMotionIntoPosition main_0200ee98_usa_m2c_sweep_sp2p4_byte
#define MovePositionIntoMotion main_0200ef04_usa_m2c_sweep_sp2p4_byte
#define MoveDisplayObjectTo main_0200f084_usa_m2c_sweep_sp2p4_byte
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
#include "wwdiy/display.h"

void PushShownMotionKeyframe();            /* (motion, time, animation, x, y, curve) */
void ClearMotion();
void SetMotionOffset();
short GetDisplayObjectX();                      /* x + motionX */
short GetDisplayObjectY();

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_main_usa_180_1_arm.c): makes the place the motion has brought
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
