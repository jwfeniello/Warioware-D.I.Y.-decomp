#include "wwdiy/display.h"

extern "C" {
void UpdateWidgetIfVisible(DisplayContainer *container);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
}

/* CDisplayObjectContainer's UPDATE (vtable slot 6): while enabled, runs the
 * object's own update, then, while visible and shown, the UPDATE of every
 * child from the last to the first. */
extern "C" void UpdateWidgetChildren(DisplayContainer *container) {
  if (!container->object.flags.enabled)
    return;
  UpdateWidgetIfVisible(container);
  if (!container->object.flags.visible || !container->object.motionFlags.shown)
    return;
  DisplayReverseIterator it, previous, end;
  ChildVectorRBegin(&it, &container->children);
  while ((GetChildrenREnd(&end, &container->children), IteratorNotEqual_0200ffa0(&it, &end))) {
    DisplayObject *child = *DereferenceChildReverseIterator(&it);
    child->methods->update(child);
    ChildReverseIteratorPostIncrement(&previous, &it, 0);
  }
}
