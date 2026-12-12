/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWidgetChildren main_02010de4_usa_DrawWidgetChildren
#define GetVectorElementPtr target_0200ffe0
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"

extern "C" void DrawWidgetChildren(Collection *owner) {
  if (!owner->flags.visible || !owner->state.active)
    return;
  Item **it = owner->list;
  Item **end;
  while ((GetVectorElementPtr(&end, &owner->list), it != end)) {
    Item *item = *it++;
    item->methods[8](item);
  }
}
