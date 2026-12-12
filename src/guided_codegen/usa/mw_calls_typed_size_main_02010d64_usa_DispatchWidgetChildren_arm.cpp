/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DispatchWidgetChildren main_02010d64_usa_DispatchWidgetChildren
#define UpdateWidgetAbsolutePosition target_0200dffc
#define InitializeReverseResourceCursor target_0200ffb8
#define InitializeReverseWidgetEnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define GetVectorLastElementPtr target_0200fff4
#define PopVectorBack_02010008 target_02010008
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"

extern "C" void DispatchWidgetChildren(Collection *owner) {
  UpdateWidgetAbsolutePosition(owner);
  Iterator it, previous, end;
  InitializeReverseResourceCursor(&it, &owner->list);
  while ((InitializeReverseWidgetEnd(&end, &owner->list), IteratorNotEqual_0200ffa0(&it, &end))) {
    Item *item = *GetVectorLastElementPtr(&it);
    item->methods[7](item);
    PopVectorBack_02010008(&previous, &it, 0);
  }
}
