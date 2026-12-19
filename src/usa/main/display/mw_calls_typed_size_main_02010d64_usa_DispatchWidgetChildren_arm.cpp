/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateContainerPositions main_02010d64_usa_DispatchWidgetChildren
#define UpdateWidgetAbsolutePosition target_0200dffc
#define ChildVectorRBegin target_0200ffb8
#define GetChildrenREnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define DereferenceChildReverseIterator target_0200fff4
#define ChildReverseIteratorPostIncrement target_02010008
/* NAMES END */
#include "wwdiy/display.h"

extern "C" {
void UpdateWidgetAbsolutePosition(DisplayContainer *container);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
}

/* CDisplayObjectContainer's LAYOUT (vtable slot 7): computes the
 * container's screen position, then runs LAYOUT on every child from the
 * last to the first, so each child is placed from its parent's new
 * position. */
extern "C" void UpdateContainerPositions(DisplayContainer *container) {
  UpdateWidgetAbsolutePosition(container);
  DisplayReverseIterator it, previous, end;
  ChildVectorRBegin(&it, &container->children);
  while ((GetChildrenREnd(&end, &container->children), IteratorNotEqual_0200ffa0(&it, &end))) {
    DisplayObject *child = *DereferenceChildReverseIterator(&it);
    child->methods->layout(child);
    ChildReverseIteratorPostIncrement(&previous, &it, 0);
  }
}
