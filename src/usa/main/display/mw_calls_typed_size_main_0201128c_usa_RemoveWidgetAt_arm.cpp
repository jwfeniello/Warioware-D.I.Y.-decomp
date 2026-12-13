/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveWidgetAt main_0201128c_usa_RemoveWidgetAt
#define GetDisplayChild target_0201168c
#define IteratorAdd target_02010c90
#define EraseWidgetVectorItem target_020112ec
/* NAMES END */
#include "wwdiy/display.h"
extern "C" {
DisplayObject *GetDisplayChild(DisplayContainer *container, unsigned index);
void IteratorAdd(DisplayIterator *out, const DisplayIterator *it, unsigned count),
    EraseWidgetVectorItem(DisplayIterator *next, DisplayChildVector *children, DisplayIterator position);
}

/* CDisplayObjectContainer's REMOVE_CHILD_AT (vtable slot 17): takes child
 * `index` out of the vector and returns it, or 0 when there is none. The
 * child's parent is left as it was. */
extern "C" DisplayObject *RemoveWidgetAt(DisplayContainer *container, unsigned index) {
  if (index >= container->children.size)
    return 0;
  DisplayObject *child = GetDisplayChild(container, index);
  DisplayIterator next, position, first;
  first.position = container->children.data;
  IteratorAdd(&position, &first, index);
  EraseWidgetVectorItem(&next, &container->children, position);
  return child;
}
