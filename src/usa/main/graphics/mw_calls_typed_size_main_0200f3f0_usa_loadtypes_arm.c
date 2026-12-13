/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlideOutMotion main_0200f3f0_usa_loadtypes
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

/* Declared with unsigned int arguments: the retail code passes fromY on
 * without narrowing it to 16 bits. */
extern void PushMotionKeyframe(WidgetMotion *motion, unsigned int time, unsigned int animation,
                              unsigned int x, unsigned int y, unsigned int curve, unsigned int flags);
extern void ClearMotion(WidgetMotion *motion);

/* Where the motion parks the object at its end: far below the screen. */
#define OFF_SCREEN_Y 1000

/* Replaces the object's motion with a slide: shown at (fromX, fromY) at
 * frame 0, locked from frame 1 while it eases in to (toX, toY) by frame 8,
 * hidden from there, and moved off the screen at frame 16. The motion is
 * set to play backwards, so it waits at its start; played forwards it
 * slides out, backwards from its end it slides in. */
void SetSlideOutMotion(DisplayObject *object, short fromX, int fromY, short toX, short toY) {
    ClearMotion(WIDGET_MOTION(object));
    PushMotionKeyframe(WIDGET_MOTION(object), 0, -1, fromX, fromY, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(WIDGET_MOTION(object), 1, -1, fromX, fromY, MOTION_CURVE_EASE_IN,
                      MOTION_KEY_SHOWN | MOTION_KEY_LOCKED);
    PushMotionKeyframe(WIDGET_MOTION(object), 8, -1, toX, toY, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
    /* The cast makes the code load toY again, as the retail code does. */
    PushMotionKeyframe(WIDGET_MOTION(object), 15, -1, toX, (short)toY, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
    PushMotionKeyframe(WIDGET_MOTION(object), 16, -1, toX, OFF_SCREEN_Y, MOTION_CURVE_HOLD, MOTION_KEY_LOCKED);
    WIDGET_MOTION(object)->control.reverse = 1;
}
