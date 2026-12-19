/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructEventObject main_0204f474_usa_ast
/* NAMES END */
#include "wwdiy/event_script.h"

extern int target_020c29cc;        /* CEvent::CEventObj's vtable */

/* Builds an object of the tutorial stage (C++ class CEvent::CEventObj):
 * first animation and frame, no sprites yet. */
void ConstructEventObject(EventObject *object)
{
    int i;
    EventObject *slot;

    i = 0;
    object->vtable = &target_020c29cc;
    object->marked = 0;
    object->animation = 0;
    object->frame = 0;
    do {
        slot = (EventObject *)((unsigned char *)object + i * 4);
        slot->sprites[0] = 0;
        i += 1;
    } while (i < EVENT_OBJECT_SPRITES);
}
