/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlideOutRight main_0200f520_usa_m2c
#define JumpObjectMotionToStart main_0200e47c_usa_m2c
#define DidTouchMove main_0200e7ac_usa_m2c
#define SetMotionReverse main_0200ee2c_usa_m2c
#define PlaceDisplayObjectAt main_0200ef78_usa_m2c
#define MoveUpThen main_0200f350_usa_m2c
#define MoveLeftThen main_0200f3b4_usa_m2c
#define GetTouchHistoryEntry target_02005950
#define MoveDisplayObjectByThen target_0200f2cc
#define SetSlideOutMotion target_0200f3f0
#define JumpObjectMotionToEnd target_0200e360
#define NotifyMotionAtStart target_0200e960
#define NotifyMotionAtEnd target_0200e9b4
#define PlaceDisplayObject target_0200ef44
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"
#include "wwdiy/system.h"

void JumpObjectMotionToEnd();
void NotifyMotionAtStart();
void NotifyMotionAtEnd();
void PlaceDisplayObject();
void MoveDisplayObjectByThen();
void SetSlideOutMotion();                  /* (object, x0, y0, x1, y1) */
short GetDisplayObjectX();                      /* x + motionX */
short GetDisplayObjectY();
TouchSample *GetTouchHistoryEntry();       /* (input, samples back from the newest) */

#define MOTION_CONTROL_BYTE(object) (*(unsigned char *)&WIDGET_MOTION(object)->control)

/* A slide motion to the right by `distance`, which waits at its start until
 * it is played forwards (see SetSlideOutMotion). */
void SetSlideOutRight(DisplayObject *object, short distance) {
    SetSlideOutMotion(object, 0, 0, distance, 0);
}

/* Jumps to the start of the object's motion and runs the callbacks that
 * playing it backwards would have run; nothing without keyframes. */
void JumpObjectMotionToStart(DisplayObject *object) {
    if (object->keyframeCount == 0) {
        return;
    }
    WIDGET_MOTION(object)->control.reverse = 1;
    JumpObjectMotionToEnd();           /* the object, still in its register */
}

/* Whether the touch moved between two samples of the touch history: the one
 * `back` samples old and the one before it. */
int DidTouchMove(TouchInput *input, int back) {
    int moved;
    TouchSample *newer;
    TouchSample *newerAgain;

    moved = 1;
    newer = GetTouchHistoryEntry();        /* (input, back), still in their registers */
    if ((newer->x - GetTouchHistoryEntry(input, back + 1)->x) == 0) {
        newerAgain = GetTouchHistoryEntry(input, back);
        if ((newerAgain->y - GetTouchHistoryEntry(input, back + 1)->y) == 0) {
            moved = 0;
        }
    }
    return moved;
}

/* Sets the direction of the object's motion. When it is already at the end
 * it would run to, the callback for that end runs at once. */
void SetMotionReverse(DisplayObject *object, int reverse) {
    /* control.reverse = reverse, as masks: the bit-field store compiles
     * differently here. */
    MOTION_CONTROL_BYTE(object) = (MOTION_CONTROL_BYTE(object) & ~MOTION_REVERSE) | (reverse & MOTION_REVERSE);
    if (reverse != 0) {
        NotifyMotionAtStart();             /* (object) */
        return;
    }
    NotifyMotionAtEnd();
}

/* Puts an object at the position of another one and ends its motion. */
void PlaceDisplayObjectAt(DisplayObject *object, DisplayObject *other) {
    short x;

    x = GetDisplayObjectX(other);
    PlaceDisplayObject(object, x, GetDisplayObjectY(other));
}

/* Moves an object up by `distance` in `frames` frames and then runs a
 * callback (its two words) on `receiver`. */
void MoveUpThen(DisplayObject *object, int distance, unsigned short frames, int receiver, int callback0,
                            int callback1) {
    MoveDisplayObjectByThen(object, 0, (short)(0 - distance), frames, receiver, callback0, callback1);
}

/* The same to the left. */
void MoveLeftThen(DisplayObject *object, int distance, unsigned short frames, int receiver, int callback0,
                          int callback1) {
    MoveDisplayObjectByThen(object, (short)(0 - distance), 0, frames, receiver, callback0, callback1);
}
