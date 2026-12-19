/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveDisplayObjectByThen main_0200f2cc_usa_m2c_consensus_sweep_sp2p4_natural
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define MoveDisplayObjectTo target_0200f084
/* NAMES END */
#include "wwdiy/display.h"
#include "wwdiy/widget.h"

short GetAbsoluteX(void *);                /* x + motionX */
short GetAbsoluteY(void *);
void MoveDisplayObjectTo(void *, short, int, unsigned short, unsigned char);

/* Moves an object by (dx, dy) in `frames` frames, slow at the start, and then
 * runs a callback on `receiver`. The callback comes as its two words. */
void MoveDisplayObjectByThen(DisplayObject *object, short dx, short dy, unsigned short frames, int receiver,
                                    int callback0, int callback1) {
    short x;

    *(int *)&object->receiver = receiver;
    ((int *)&object->done)[0] = callback0;
    ((int *)&object->done)[1] = callback1;
    x = GetAbsoluteX(object);
    MoveDisplayObjectTo(object, (short)(dx + x), (int)(short)(dy + GetAbsoluteY(object)), frames,
                                    MOTION_CURVE_EASE_IN);
    WIDGET_MOTION(object)->control.reverse = 1;
}
