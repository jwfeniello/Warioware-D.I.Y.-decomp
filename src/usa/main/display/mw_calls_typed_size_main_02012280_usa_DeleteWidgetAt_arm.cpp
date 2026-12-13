/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteWidgetAt main_02012280_usa_DeleteWidgetAt
#define GetDisplayChild target_0201168c
#define IteratorAdd target_02010c90
#define EraseWidgetVectorItem target_020112ec
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/display.h"
extern "C" {
DisplayObject *GetDisplayChild(DisplayContainer *container, unsigned index);
void IteratorAdd(DisplayIterator *out, const DisplayIterator *it, unsigned count),
    EraseWidgetVectorItem(DisplayIterator *next, DisplayChildVector *children, DisplayIterator position);
void FreeHeapLocked(void *block);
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
