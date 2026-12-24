typedef unsigned int u32;

/* The element comparison: nonzero when a sorts before b. */
typedef int (*Compare)(u32, u32);

/* A vector iterator over 32-bit elements (container children). */
struct SortIterator {
  u32 *p;
};

/* Its own copy of QuickSort's gQuickSortPivotOffset. */
#define gQuickSortRefPivotOffset target_020c0508

extern "C" {
extern int gQuickSortRefPivotOffset;
void SelectionSort(SortIterator, SortIterator, Compare *);
void IteratorAdd(SortIterator *, const SortIterator *, int);
void IteratorSubtract(SortIterator *, const SortIterator *, int);
void SortThreeWidgets(SortIterator, SortIterator, SortIterator, Compare *);
void SwapObjectPointers(u32 *, u32 *);
/* QuickSortRef itself, by its link name. */
void target_0201071c(SortIterator, SortIterator, Compare &);
}

/* Whether iterator `a` is before `b`; `a.p < b.p` written inline compiles
 * differently at its one use. */
static inline bool LessR(const SortIterator &a, const SortIterator &b) { return a.p < b.p; }

/* QuickSort with the comparison passed by reference: it sorts the smaller part
 * of each range for QuickSort and for itself. */
extern "C" void QuickSortRef(SortIterator first, SortIterator last, Compare &comp) {
  for (;;) {
    int n = last.p - first.p;
    if (n <= 1)
      return;
    if (n <= 20) {
      SelectionSort(first, last, &comp);
      return;
    }
    SortIterator i;
    SortIterator j;
    SortIterator piv;
    IteratorAdd(&i, &first, gQuickSortRefPivotOffset % 5 + n / 4);
    if (++gQuickSortRefPivotOffset >= 5)
      gQuickSortRefPivotOffset = -4;
    IteratorAdd(&j, &first, gQuickSortRefPivotOffset % 5 + n * 3 / 4);
    if (++gQuickSortRefPivotOffset >= 5)
      gQuickSortRefPivotOffset = -4;
    IteratorSubtract(&piv, &last, 1);
    SortThreeWidgets(i, j, piv, &comp);
    i = first;
    j = piv;
    while (comp(*i.p, *piv.p))
      ++i.p;
    do {
      --j.p;
    } while (i.p != j.p && !comp(*j.p, *piv.p));
    if (i.p < j.p) {
      SwapObjectPointers(i.p, j.p);
      ++i.p;
      for (;;) {
        while (comp(*i.p, *piv.p))
          ++i.p;
        do {
          --j.p;
        } while (!comp(*j.p, *piv.p));
        if (i.p >= j.p)
          break;
        SwapObjectPointers(i.p, j.p);
        ++i.p;
      }
    }
    if (i.p == first.p) {
      SwapObjectPointers(i.p, piv.p);
      ++i.p;
      j = last;
      --j.p;
      if (!comp(*first.p, *j.p)) {
        while (i.p != last.p && !comp(*first.p, *i.p))
          ++i.p;
        if (i.p < j.p)
          SwapObjectPointers(i.p, j.p);
      }
      if (LessR(i, j)) {
        for (;;) {
          while (!comp(*first.p, *i.p))
            ++i.p;
          do {
            --j.p;
          } while (comp(*first.p, *j.p));
          if (i.p >= j.p)
            break;
          SwapObjectPointers(i.p, j.p);
          ++i.p;
        }
      }
      first = i;
    } else if (i.p - first.p < last.p - i.p) {
      target_0201071c(first, i, comp);
      first = i;
    } else {
      target_0201071c(i, last, comp);
      last = i;
    }
  }
}
