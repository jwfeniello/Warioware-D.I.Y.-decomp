/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetDisplayChild main_0201168c_usa_entry_at
/* NAMES END */
#include "wwdiy/display.h"

/* Returns child `index` of a container, or 0 when there is no such child. */
DisplayObject *GetDisplayChild(const DisplayContainer *container, unsigned int index) {
    if (index >= container->children.size) return 0;
    return container->children.data[index];
}
