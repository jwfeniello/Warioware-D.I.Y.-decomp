/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetChildren main_02010cb4_usa_UpdateWidgetChildren
#define UpdateWidgetIfVisible target_0200dfd4
#define InitializeReverseResourceCursor target_0200ffb8
#define InitializeReverseWidgetEnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define GetVectorLastElementPtr target_0200fff4
#define PopVectorBack_02010008 target_02010008
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"

extern "C" void UpdateWidgetChildren(Collection *owner) {
  if (!owner->flags.enabled)
    return;
  UpdateWidgetIfVisible(owner);
  if (!owner->flags.visible || !owner->state.active)
    return;
  Iterator it, previous, end;
  InitializeReverseResourceCursor(&it, &owner->list);
  while ((InitializeReverseWidgetEnd(&end, &owner->list), IteratorNotEqual_0200ffa0(&it, &end))) {
    Item *item = *GetVectorLastElementPtr(&it);
    item->methods[6](item);
    PopVectorBack_02010008(&previous, &it, 0);
  }
}
