/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuickSort main_0201034c_usa_QuickSort
#define SwapObjectPointers target_02010af4
#define QuickSortRef target_0201071c
#define SelectionSort target_02010be0
#define IteratorAdd target_02010c90
#define IteratorSubtract target_02010ca0
#define SortThreeWidgets target_02010b08
/* NAMES END */
typedef unsigned int u32;

/* The element comparison: nonzero when a sorts before b. */
typedef int (*Compare)(u32, u32);

/* A vector iterator over 32-bit elements (container children). */
struct SortIterator {
  u32 *p;
};

/* gQuickSortPivotOffset (data_020c0504, starts at -4): moves the two
 * sample positions by -4..4 on each call so equal-looking inputs do not
 * always pick the same pivots. */
#define gQuickSortPivotOffset target_020c0504

extern "C" {
extern int gQuickSortPivotOffset;
void SelectionSort(SortIterator, SortIterator, Compare *);
void IteratorAdd(SortIterator *, const SortIterator *, int);
void IteratorSubtract(SortIterator *, const SortIterator *, int);
void SortThreeWidgets(SortIterator, SortIterator, SortIterator, Compare *);
void SwapObjectPointers(u32 *, u32 *);
void QuickSortRef(SortIterator, SortIterator, Compare *);
}

/* `a.p < b.p` written inline compiles differently at its one use. */
#pragma always_inline on
/* Whether iterator `a` is before `b`. */
static inline bool LessR(const SortIterator &a, const SortIterator &b) { return a.p < b.p; }

/* The MSL std::sort step for 32-bit elements, used to sort a container's
 * children by order (UpdateChildren, FindHitChildWidget): ranges of up to
 * 20 elements go to SelectionSort; longer ones are partitioned around the
 * median of three samples (at about 1/4, 3/4 and the end), the smaller
 * part sorted by recursion (QuickSortRef) and the larger one by the loop. */
extern "C" void QuickSort(SortIterator first, SortIterator last, Compare comp) {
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
    IteratorAdd(&i, &first, gQuickSortPivotOffset % 5 + n / 4);
    if (++gQuickSortPivotOffset >= 5)
      gQuickSortPivotOffset = -4;
    IteratorAdd(&j, &first, gQuickSortPivotOffset % 5 + n * 3 / 4);
    if (++gQuickSortPivotOffset >= 5)
      gQuickSortPivotOffset = -4;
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
      QuickSortRef(first, i, &comp);
      first = i;
    } else {
      QuickSortRef(i, last, &comp);
      last = i;
    }
  }
}
