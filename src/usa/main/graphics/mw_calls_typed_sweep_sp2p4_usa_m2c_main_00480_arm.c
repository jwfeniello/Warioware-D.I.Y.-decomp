/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlideOutAndParkMotion main_0200f6b4_usa_m2c_sweep_sp2p4_byte
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

void PushMotionKeyframe();                 /* (motion, time, animation, x, y, curve, flags) */
void ClearMotion();

#define PARKED_Y 1000                      /* far below the screen */

/* Gives an object a motion that slides it from (x0, y0) to (x1, y1), relative
 * to its place, over frames 1-7; after that it is hidden, and from frame 8 on
 * it is parked below the screen, out of the way of the touch. The motion
 * waits at its start until it is played forwards; SetSlideOutMotion is the
 * same without the parking. */
void SetSlideOutAndParkMotion(DisplayObject *object, short x0, int y0, short x1, short y1) {
    ClearMotion(object->motion);
    PushMotionKeyframe(object->motion, 0, -1, x0, y0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(object->motion, 1, -1, x0, y0, MOTION_CURVE_EASE_IN, MOTION_KEY_SHOWN | MOTION_KEY_LOCKED);
    PushMotionKeyframe(object->motion, 7, -1, x1, (int)y1, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
    PushMotionKeyframe(object->motion, 8, -1, x1, PARKED_Y, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
    WIDGET_MOTION(object)->control.reverse = 1;
}
