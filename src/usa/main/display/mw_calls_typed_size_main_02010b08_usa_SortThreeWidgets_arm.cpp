/* A vector iterator over pointer elements (container children). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortThreeWidgets main_02010b08_usa_SortThreeWidgets
#define SwapObjectPointers target_02010af4
/* NAMES END */
struct SortIterator {
  void **position;
};
/* Nonzero when a sorts before b. */
typedef int (*Predicate)(void *, void *);
struct Compare {
  Predicate less;
};
extern "C" void SwapObjectPointers(void **, void **);

/* The median-of-three step of QuickSort: swaps the elements at a, b and c
 * so that a <= c <= b, leaving the median at c, which QuickSort then uses
 * as the pivot. */
extern "C" void SortThreeWidgets(SortIterator a, SortIterator b, SortIterator c,
                                 Compare *compare) {
  int cNotBeforeA = !compare->less(*c.position, *a.position);
  int bNotBeforeC = !compare->less(*b.position, *c.position);
  if (cNotBeforeA && bNotBeforeC)
    return;
  if (!cNotBeforeA && !bNotBeforeC) {
    SwapObjectPointers(a.position, b.position);
    return;
  }
  if (compare->less(*b.position, *a.position))
    SwapObjectPointers(a.position, b.position);
  if (cNotBeforeA)
    SwapObjectPointers(b.position, c.position);
  else
    SwapObjectPointers(a.position, c.position);
}
