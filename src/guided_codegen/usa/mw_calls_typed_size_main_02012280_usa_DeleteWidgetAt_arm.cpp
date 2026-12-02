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
Item *target_0201168c(WidgetList *, unsigned);
void target_02010c90(Position *, const Position *, unsigned),
    target_020112ec(Position *, WidgetVector *, Position);
}

extern "C" void target_0200274c(void *);

extern "C" Item *main_02012280_usa_DeleteWidgetAt(WidgetList *w,
                                                  unsigned index) {
  if (index >= w->children.size)
    return 0;
  Item *item = target_0201168c(w, index);
  Position next, offset, first;
  first.current = w->children.data;
  target_02010c90(&offset, &first, index);
  target_020112ec(&next, &w->children, offset);
  if (item)
    target_0200274c(item);
  return 0;
}
