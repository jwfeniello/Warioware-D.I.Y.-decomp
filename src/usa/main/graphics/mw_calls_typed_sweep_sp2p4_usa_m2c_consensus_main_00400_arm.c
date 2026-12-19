/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsChildWidgetTouchable main_0200df5c_usa_m2c_consensus_sweep_sp2p4_volatile
#define UpdateWidgetIfVisible main_0200dfd4_usa_m2c_consensus_sweep_sp2p4_natural
#define UpdateWidgetTouchButtonState target_0200e56c
#define InvokeWidgetCallback target_0200e814
#define RunMotionCallbacks target_0200e854
/* NAMES END */
#include "wwdiy/display.h"

int UpdateWidgetTouchButtonState(void *, int, int);
void InvokeWidgetCallback(void *);         /* the `step` callback */
void RunMotionCallbacks(void *);

/* The fields are read through volatile and their bits with shifts, which
 * keeps the retail order of the reads and the bit-field code. */
#define BIT(byte, n) ((unsigned int)((byte) << (31 - (n))) >> 31)
#define FLAG_BYTE(object) (*(volatile unsigned char *)&(object)->flags)
#define MOTION_FLAG_BYTE(object) (*(volatile unsigned char *)&(object)->motionFlags)
#define FLAG_VISIBLE 3                     /* bit numbers: DisplayFlags */
#define FLAG_ENABLED 5
#define FLAG_LOCKED 7
#define MOTION_FLAG_SHOWN 0                /* DisplayMotionFlags */
#define MOTION_FLAG_LOCKED 1

/* CDisplayObject's TOUCH: handles the touch when the object takes part in it,
 * that is enabled, with a receiver, shown and not locked. `handled` tells
 * whether another object has taken the touch, `blocked` whether one above
 * this one covers it. Returns whether it is handled now. */
int IsChildWidgetTouchable(DisplayObject *object, int handled, int blocked) {
    unsigned char motionFlags;
    unsigned char flags;

    if (BIT(FLAG_BYTE(object), FLAG_ENABLED) == 0) {
        return 0;
    }
    if (*(void *volatile *)&object->receiver == 0) {
        return 0;
    }
    flags = FLAG_BYTE(object);
    if ((BIT(flags, FLAG_VISIBLE) == 0) ||
        (motionFlags = MOTION_FLAG_BYTE(object), BIT(motionFlags, MOTION_FLAG_SHOWN) == 0)) {
        return 0;
    }
    if ((BIT(flags, FLAG_LOCKED) != 0) || (BIT(motionFlags, MOTION_FLAG_LOCKED) != 0)) {
        return 0;
    }
    return UpdateWidgetTouchButtonState(object, handled, blocked);
}

/* CDisplayObject's UPDATE: while the object is enabled, runs the callbacks its
 * motion has reached and then its own `step`. */
void UpdateWidgetIfVisible(DisplayObject *object) {
    if (object->flags.enabled == 0) {
        return;
    }
    RunMotionCallbacks(object);
    InvokeWidgetCallback(object);
}
