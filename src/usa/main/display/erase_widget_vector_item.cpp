#include "wwdiy/display.h"
extern "C" {
void MemClear(void *, unsigned);
void *memmove(void *, const void *, unsigned);
}

/* std::vector<CDisplayObject *>::erase(position): moves the elements after
 * `position` down by one, shrinks the vector and returns `position` (now
 * the element that followed). The MemClear of `scratch` is an inlined
 * empty-object construction kept from the retail code; the volatile read
 * of `position` makes it load from the stack as the retail code does. */
extern "C" void EraseWidgetVectorItem(DisplayIterator *next, DisplayChildVector *children,
                                      DisplayIterator position) {
  DisplayObject **p = (*(volatile DisplayIterator *)&position).position;
  char scratch;
  MemClear(&scratch, 1);
  int after = (int)((char *)(children->data + children->size) - (char *)p) / 4 - 1;
  memmove(p, p + 1, after * 4);
  --children->size;
  next->position = p;
}
