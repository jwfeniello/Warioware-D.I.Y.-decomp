/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChildVectorRBegin main_0200ffb8_usa_InitializeReverseResourceCursor
#define GetVectorElementPtr target_0200ffe0
/* NAMES END */
#include "wwdiy/display.h"
/* 0x0200ffe0: the vector's end(). */
extern "C" void GetVectorElementPtr(DisplayIterator *, DisplayChildVector *);

/* rbegin() of a container's child vector: a reverse iterator whose base
 * position is end(). */
extern "C" void
ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children) {
  DisplayIterator end;
  GetVectorElementPtr(&end, children);
  DisplayIterator copy = end;
  it->current = copy.position;
}
