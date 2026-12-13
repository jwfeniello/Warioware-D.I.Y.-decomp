/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChildrenREnd main_02010028_usa_InitializeReverseWidgetEnd
/* NAMES END */
#include "wwdiy/display.h"

/* rend() of a container's child vector: a reverse iterator whose base is
 * the first element. The two iterator copies on the stack are kept from
 * the inlined std::reverse_iterator constructor; assigning `current`
 * directly compiles without the stack stores. */
extern "C" void GetChildrenREnd(DisplayReverseIterator *end, DisplayChildVector *children) {
  DisplayObject **first = children->data;
  DisplayIterator base;
  base.position = first;
  DisplayIterator copy = base;
  end->current = copy.position;
}
