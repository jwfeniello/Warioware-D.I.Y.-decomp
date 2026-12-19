/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TickDisplayContainer main_0200fef8_usa_UpdateChildWidgetsWithTime
#define TickDisplayObject target_0200df2c
#define ChildVectorRBegin target_0200ffb8
#define GetChildrenREnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define DereferenceChildReverseIterator target_0200fff4
#define ChildReverseIteratorPostIncrement target_02010008
/* NAMES END */
#include "wwdiy/display.h"

extern "C" {
void TickDisplayObject(DisplayContainer *container, int delta);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
}

/* CDisplayObjectContainer's TICK (vtable slot 4): its own TICK, then,
 * while visible and shown, the TICK of every child from the last to the
 * first, with the same delta. */
extern "C" void TickDisplayContainer(DisplayContainer *container, int delta) {
  TickDisplayObject(container, delta);
  if (!container->object.flags.visible || !container->object.motionFlags.shown)
    return;
  DisplayReverseIterator it, previous, end;
  ChildVectorRBegin(&it, &container->children);
  while ((GetChildrenREnd(&end, &container->children), IteratorNotEqual_0200ffa0(&it, &end))) {
    DisplayObject *child = *DereferenceChildReverseIterator(&it);
    DISPLAY_VIRTUAL(child)->Tick(delta);
    ChildReverseIteratorPostIncrement(&previous, &it, 0);
  }
}
