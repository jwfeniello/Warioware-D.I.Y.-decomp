/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveEventObject main_0204f2e8_usa_m2c_context_sweep_sp2p4_byte
#define MoveEventObjectSprites target_0204f5e0
/* NAMES END */
#include "wwdiy/event_script.h"

extern int MoveEventObjectSprites();

/* Message tag 20: moves object `object` of the tutorial stage to (x, y) in
 * `frames` frames (0 at once). */
void MoveEventObject(EventScene *scene, int object, unsigned short x, int y, unsigned short frames) {
    if (object < 0) {
        return;
    }
    if (object >= EVENT_OBJECTS) {
        return;
    }
    MoveEventObjectSprites((object * sizeof(EventObject)) + (int)scene->objects, frames, (int)x, y);
}
