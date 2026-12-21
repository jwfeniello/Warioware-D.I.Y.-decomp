#include "wwdiy/display.h"
/* 0x0200ffe0: the vector's end(). */
extern "C" void GetChildVectorEnd(DisplayIterator *, DisplayChildVector *);

/* rbegin() of a container's child vector: a reverse iterator whose base
 * position is end(). */
extern "C" void
ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children) {
  DisplayIterator end;
  GetChildVectorEnd(&end, children);
  DisplayIterator copy = end;
  it->current = copy.position;
}
