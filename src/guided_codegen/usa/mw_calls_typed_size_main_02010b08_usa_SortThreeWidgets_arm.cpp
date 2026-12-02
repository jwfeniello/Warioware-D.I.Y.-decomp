struct Cursor {
  void **position;
};
typedef int (*Predicate)(void *, void *);
struct Compare {
  Predicate less;
};
extern "C" void target_02010af4(void **, void **);

extern "C" void main_02010b08_usa_SortThreeWidgets(Cursor a, Cursor b, Cursor c,
                                                   Compare *compare) {
  int lower = !compare->less(*c.position, *a.position);
  int upper = !compare->less(*b.position, *c.position);
  if (lower && upper)
    return;
  if (!lower && !upper) {
    target_02010af4(a.position, b.position);
    return;
  }
  if (compare->less(*b.position, *a.position))
    target_02010af4(a.position, b.position);
  if (lower)
    target_02010af4(b.position, c.position);
  else
    target_02010af4(a.position, c.position);
}
