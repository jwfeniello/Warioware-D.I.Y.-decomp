/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindHitChildWidget main_0201153c_usa_FindHitChildWidget
#define GetVectorLastElementPtr target_0200fff4
#define FindHitWidget target_0200fdd8
#define ComparePriorityGreater target_02010044
#define QuickSort target_0201034c
#define GetVectorElementPtr target_0200ffe0
#define InitializeReverseResourceCursor target_0200ffb8
#define InitializeReverseWidgetEnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define PopVectorBack_02010008 target_02010008
/* NAMES END */
#include "src/guided_codegen/usa/widget_children.h"
struct Cursor {
  Item **position;
};
extern "C" {
Item *FindHitWidget(Collection *, short, short);
int ComparePriorityGreater(Item *, Item *);
void QuickSort(Cursor, Cursor, int (*)(Item *, Item *));
}
struct DispatchFlags {
  unsigned char before : 7, disabled : 1;
};

extern "C" Item *FindHitChildWidget(Collection *owner,
                                                      short x, short y) {
  Iterator it;
  Item *hit = FindHitWidget(owner, x, y);
  if (hit)
    return hit;
  if (!owner->flags.visible || !owner->state.active)
    return 0;
  if (((unsigned char *)owner)[0xd4]) {
    Cursor first = {owner->list};
    Cursor last;
    GetVectorElementPtr(&last.position, &owner->list);
    QuickSort(first, last, ComparePriorityGreater);
  }
  Iterator previous, end;
  InitializeReverseResourceCursor(&it, &owner->list);
  while ((InitializeReverseWidgetEnd(&end, &owner->list), IteratorNotEqual_0200ffa0(&it, &end))) {
    if (((DispatchFlags *)((char *)owner + 32))->disabled)
      break;
    if (((Collection *)*GetVectorLastElementPtr(&it))->flags.visible &&
        ((Collection *)*GetVectorLastElementPtr(&it))->state.active) {
      Item *item = *GetVectorLastElementPtr(&it);
      typedef Item *(*Pick)(Item *, short, short);
      hit = ((Pick)item->methods[15])(item, x, y);
      if (hit)
        return hit;
    }
    PopVectorBack_02010008(&previous, &it, 0);
  }
  return 0;
}
