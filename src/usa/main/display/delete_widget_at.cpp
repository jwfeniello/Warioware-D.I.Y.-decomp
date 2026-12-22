#include "wwdiy/display.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
DisplayObject *GetDisplayChild(DisplayContainer *container, unsigned index);
void IteratorAdd(DisplayIterator *out, const DisplayIterator *it, unsigned count),
    EraseWidgetVectorItem(DisplayIterator *next, DisplayChildVector *children, DisplayIterator position);
}

/* CActiveMessage's REMOVE_CHILD_AT (vtable slot 17): takes child `index`
 * out of the vector and frees its memory (no destructor call: the
 * message's characters are sprites it allocated itself in
 * BuildTextGlyphs). Always returns 0. */
extern "C" DisplayObject *DeleteWidgetAt(DisplayMessage *message, unsigned index) {
  if (index >= message->container.children.size)
    return 0;
  DisplayObject *child = GetDisplayChild(&message->container, index);
  DisplayIterator next, position, first;
  first.position = message->container.children.data;
  IteratorAdd(&position, &first, index);
  EraseWidgetVectorItem(&next, &message->container.children, position);
  if (child)
    FreeHeapLocked(child);
  return 0;
}
