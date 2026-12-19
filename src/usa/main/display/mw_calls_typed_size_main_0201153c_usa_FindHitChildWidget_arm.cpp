/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindHitChildWidget main_0201153c_usa_FindHitChildWidget
#define DereferenceChildReverseIterator target_0200fff4
#define FindHitWidget target_0200fdd8
#define ComparePriorityGreater target_02010044
#define QuickSort target_0201034c
#define GetChildVectorEnd target_0200ffe0
#define ChildVectorRBegin target_0200ffb8
#define GetChildrenREnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define ChildReverseIteratorPostIncrement target_02010008
/* NAMES END */
#include "wwdiy/display.h"
extern "C" {
DisplayObject *FindHitWidget(DisplayContainer *container, short x, short y);
int ComparePriorityGreater(DisplayObject *a, DisplayObject *b);
void QuickSort(DisplayIterator first, DisplayIterator last, int (*compare)(DisplayObject *, DisplayObject *));
void GetChildVectorEnd(DisplayObject ***end, DisplayChildVector *children);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
}

/* CDisplayObjectContainer's FIND_HIT (vtable slot 15): the object at
 * (x, y). The container's own test (FindHitWidget) comes first; then,
 * while visible and shown, the children are sorted when sortChildren is
 * set and asked from the last (lowest order) to the first, stopping when
 * the container is locked. Returns 0 when nothing is hit. */
extern "C" DisplayObject *FindHitChildWidget(DisplayContainer *container, short x, short y) {
  DisplayReverseIterator it;
  DisplayObject *hit = FindHitWidget(container, x, y);
  if (hit)
    return hit;
  if (!container->object.flags.visible || !container->object.motionFlags.shown)
    return 0;
  if (container->sortChildren) {
    DisplayIterator first = {container->children.data};
    DisplayIterator last;
    GetChildVectorEnd(&last.position, &container->children);
    QuickSort(first, last, ComparePriorityGreater);
  }
  DisplayReverseIterator previous, end;
  ChildVectorRBegin(&it, &container->children);
  while ((GetChildrenREnd(&end, &container->children), IteratorNotEqual_0200ffa0(&it, &end))) {
    if (container->object.flags.locked)
      break;
    if ((*DereferenceChildReverseIterator(&it))->flags.visible &&
        (*DereferenceChildReverseIterator(&it))->motionFlags.shown) {
      DisplayObject *child = *DereferenceChildReverseIterator(&it);
      hit = child->methods->findHit(child, x, y);
      if (hit)
        return hit;
    }
    ChildReverseIteratorPostIncrement(&previous, &it, 0);
  }
  return 0;
}
