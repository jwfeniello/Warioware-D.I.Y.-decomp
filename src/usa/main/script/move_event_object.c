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
