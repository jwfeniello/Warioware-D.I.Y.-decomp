#include "wwdiy/event_script.h"

/* Sprite `which` (enum EventObjectSprite) of an object, 0 when it has none.
 * The sprites are addressed as the object plus i * 4. */
unsigned int GetEventObjectSprite(int object, int which) {
    if ((which >= 0) && (which < EVENT_OBJECT_SPRITES)) {
        return (unsigned int)((EventObject *)(object + (which * 4)))->sprites[0];
    }
    return 0U;
}
