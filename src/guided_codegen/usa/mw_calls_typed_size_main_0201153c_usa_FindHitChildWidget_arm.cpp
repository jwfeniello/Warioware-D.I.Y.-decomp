#include "src/guided_codegen/usa/widget_children.h"
struct Cursor {
  Item **position;
};
extern "C" {
Item *target_0200fdd8(Collection *, short, short);
int target_02010044(Item *, Item *);
void target_0201034c(Cursor, Cursor, int (*)(Item *, Item *));
}
struct DispatchFlags {
  unsigned char before : 7, disabled : 1;
};

extern "C" Item *main_0201153c_usa_FindHitChildWidget(Collection *owner,
                                                      short x, short y) {
  Iterator it;
  Item *hit = target_0200fdd8(owner, x, y);
  if (hit)
    return hit;
  if (!owner->flags.visible || !owner->state.active)
    return 0;
  if (((unsigned char *)owner)[0xd4]) {
    Cursor first = {owner->list};
    Cursor last;
    target_0200ffe0(&last.position, &owner->list);
    target_0201034c(first, last, target_02010044);
  }
  Iterator previous, end;
  target_0200ffb8(&it, &owner->list);
  while ((target_02010028(&end, &owner->list), target_0200ffa0(&it, &end))) {
    if (((DispatchFlags *)((char *)owner + 32))->disabled)
      break;
    if (((Collection *)*target_0200fff4(&it))->flags.visible &&
        ((Collection *)*target_0200fff4(&it))->state.active) {
      Item *item = *target_0200fff4(&it);
      typedef Item *(*Pick)(Item *, short, short);
      hit = ((Pick)item->methods[15])(item, x, y);
      if (hit)
        return hit;
    }
    target_02010008(&previous, &it, 0);
  }
  return 0;
}
