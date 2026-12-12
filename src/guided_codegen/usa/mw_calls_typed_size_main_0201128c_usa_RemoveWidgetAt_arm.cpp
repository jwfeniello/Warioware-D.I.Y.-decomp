/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveWidgetAt main_0201128c_usa_RemoveWidgetAt
#define GetEntryAt target_0201168c
#define IteratorAdd target_02010c90
#define EraseWidgetVectorItem target_020112ec
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"
struct WidgetVector {
  Item **data;
  unsigned size;
};
struct WidgetList {
  char pad[0xc8];
  WidgetVector children;
};
struct Position {
  Item **current;
};
extern "C" {
Item *GetEntryAt(WidgetList *, unsigned);
void IteratorAdd(Position *, const Position *, unsigned),
    EraseWidgetVectorItem(Position *, WidgetVector *, Position);
}

extern "C" Item *RemoveWidgetAt(WidgetList *w,
                                                  unsigned index) {
  if (index >= w->children.size)
    return 0;
  Item *item = GetEntryAt(w, index);
  Position next, offset, first;
  first.current = w->children.data;
  IteratorAdd(&offset, &first, index);
  EraseWidgetVectorItem(&next, &w->children, offset);
  return item;
}
