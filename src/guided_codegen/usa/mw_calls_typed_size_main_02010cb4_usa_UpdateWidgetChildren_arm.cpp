#include "src/guided_codegen/usa/widget_children.h"

extern "C" void main_02010cb4_usa_UpdateWidgetChildren(Collection *owner) {
  if (!owner->flags.enabled)
    return;
  target_0200dfd4(owner);
  if (!owner->flags.visible || !owner->state.active)
    return;
  Iterator it, previous, end;
  target_0200ffb8(&it, &owner->list);
  while ((target_02010028(&end, &owner->list), target_0200ffa0(&it, &end))) {
    Item *item = *target_0200fff4(&it);
    item->methods[6](item);
    target_02010008(&previous, &it, 0);
  }
}
