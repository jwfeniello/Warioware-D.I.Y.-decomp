/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortThreeWidgets main_02010b08_usa_SortThreeWidgets
#define SwapWords_02010af4 target_02010af4
/* NAMES END */
struct Cursor {
  void **position;
};
typedef int (*Predicate)(void *, void *);
struct Compare {
  Predicate less;
};
extern "C" void SwapWords_02010af4(void **, void **);

extern "C" void SortThreeWidgets(Cursor a, Cursor b, Cursor c,
                                                   Compare *compare) {
  int lower = !compare->less(*c.position, *a.position);
  int upper = !compare->less(*b.position, *c.position);
  if (lower && upper)
    return;
  if (!lower && !upper) {
    SwapWords_02010af4(a.position, b.position);
    return;
  }
  if (compare->less(*b.position, *a.position))
    SwapWords_02010af4(a.position, b.position);
  if (lower)
    SwapWords_02010af4(b.position, c.position);
  else
    SwapWords_02010af4(a.position, c.position);
}
