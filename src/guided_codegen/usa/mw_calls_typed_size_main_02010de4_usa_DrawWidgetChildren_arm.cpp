#include "src/guided_codegen/usa/widget_children.h"

extern "C" void main_02010de4_usa_DrawWidgetChildren(Collection *owner) {
  if (!owner->flags.visible || !owner->state.active)
    return;
  Item **it = owner->list;
  Item **end;
  while ((target_0200ffe0(&end, &owner->list), it != end)) {
    Item *item = *it++;
    item->methods[8](item);
  }
}
