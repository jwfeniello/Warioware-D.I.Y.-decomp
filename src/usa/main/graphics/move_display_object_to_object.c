#include "wwdiy/display.h"

int MoveDisplayObjectTo();     /* (object, x, y, frames, curve) */
short GetDisplayObjectX();                      /* x + motionX */
short GetDisplayObjectY();

/* Moves an object to the position of another one in `frames` frames. */
void MoveDisplayObjectToObject(DisplayObject *object, DisplayObject *other, unsigned short frames, int curve) {
    short x;

    x = GetDisplayObjectX(other);
    MoveDisplayObjectTo(object, x, GetDisplayObjectY(other), frames, curve);
}
