/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveDisplayObjectToObject main_0200f144_usa_m2c_integers_sweep_sp2p4_args_implicit
#define MoveDisplayObjectTo target_0200f084
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
#include "wwdiy/display.h"

int MoveDisplayObjectTo();     /* (object, x, y, frames, curve) */
short GetAbsoluteX();                      /* x + motionX */
short GetAbsoluteY();

/* Moves an object to the position of another one in `frames` frames. */
void MoveDisplayObjectToObject(DisplayObject *object, DisplayObject *other, unsigned short frames, int curve) {
    short x;

    x = GetAbsoluteX(other);
    MoveDisplayObjectTo(object, x, GetAbsoluteY(other), frames, curve);
}
