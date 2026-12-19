/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSlideOutUp main_0200f4f8_usa_m2c_consensus_integers_sweep_sp2p4_cast_implicit
#define SetSlideOutMotion target_0200f3f0
/* NAMES END */
#include "wwdiy/display.h"

void SetSlideOutMotion(void *, short, int, short, short);  /* (object, x0, y0, x1, y1) */

/* A slide motion upwards by `distance`, which waits at its start until it is
 * played forwards (see SetSlideOutMotion). */
void SetSlideOutUp(DisplayObject *object, int distance) {
    SetSlideOutMotion(object, 0, 0, 0, (0 - distance));
}
