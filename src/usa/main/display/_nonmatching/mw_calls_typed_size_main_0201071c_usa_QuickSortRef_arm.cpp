/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuickSortRef main_0201071c_usa_QuickSortRef
#define QuickSortRef_data_020c0508 target_020c0508
#define SwapObjectPointers target_02010af4
#define IteratorAdd target_02010c90
#define SelectionSort target_02010be0
#define IteratorSubtract target_02010ca0
#define SortThreeWidgets target_02010b08
/* NAMES END */
typedef unsigned int u32;

// Random-pivot introsort step over 32-bit elements (MSL-style __sort), comparator by reference.
typedef int (*Compare)(u32, u32);

struct Iter {
  u32 *p;
};

extern "C" {
extern int QuickSortRef_data_020c0508;
void SelectionSort(Iter, Iter, Compare *);
void IteratorAdd(Iter *, const Iter *, int);
void IteratorSubtract(Iter *, const Iter *, int);
void SortThreeWidgets(Iter, Iter, Iter, Compare *);
void SwapObjectPointers(u32 *, u32 *);
}

extern "C" void QuickSortRef(Iter, Iter, Compare &);

/* QuickSort (0x0201034c) with the comparison passed by reference: it sorts the
 * smaller part of each range for QuickSort and itself. */
extern "C" void QuickSortRef(Iter first, Iter last,
                                               Compare &comp) {
  for (;;) {
    int n = last.p - first.p;
    if (n <= 1)
      return;
    if (n <= 20) {
      SelectionSort(first, last, &comp);
      return;
    }
    Iter i;
    Iter j;
    Iter piv;
    IteratorAdd(&i, &first, QuickSortRef_data_020c0508 % 5 + n / 4);
    if (++QuickSortRef_data_020c0508 >= 5)
      QuickSortRef_data_020c0508 = -4;
    IteratorAdd(&j, &first, QuickSortRef_data_020c0508 % 5 + n * 3 / 4);
    if (++QuickSortRef_data_020c0508 >= 5)
      QuickSortRef_data_020c0508 = -4;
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
      j.p = last.p - 1;
      if (!comp(*first.p, *j.p)) {
        while (i.p != last.p && !comp(*first.p, *i.p))
          ++i.p;
        if (i.p < j.p)
          SwapObjectPointers(i.p, j.p);
      }
      if (i.p < j.p) {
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
      QuickSortRef(first, i, comp);
      first = i;
    } else {
      QuickSortRef(i, last, comp);
      last = i;
    }
  }
}
