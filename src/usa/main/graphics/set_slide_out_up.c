#include "wwdiy/display.h"

void SetSlideOutMotion(void *, short, int, short, short);  /* (object, x0, y0, x1, y1) */

/* A slide motion upwards by `distance`, which waits at its start until it is
 * played forwards (see SetSlideOutMotion). */
void SetSlideOutUp(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, 0, (0 - distance));
}
