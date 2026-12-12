/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuickSort main_0201034c_usa_QuickSort
#define SwapWords_02010af4 target_02010af4
#define IteratorAdd target_02010c90
#define QuickSortRef target_0201071c
#define SelectionSort target_02010be0
#define IteratorSubtract target_02010ca0
#define SortThreeWidgets target_02010b08
/* NAMES END */
typedef unsigned int u32;

// Random-pivot introsort step over 32-bit elements (MSL-style __sort).
typedef int (*Compare)(u32, u32);

struct Iter {
  u32 *p;
};

extern "C" {
extern int target_020c0504;
void SelectionSort(Iter, Iter, Compare *);
void IteratorAdd(Iter *, const Iter *, int);
void IteratorSubtract(Iter *, const Iter *, int);
void SortThreeWidgets(Iter, Iter, Iter, Compare *);
void SwapWords_02010af4(u32 *, u32 *);
void QuickSortRef(Iter, Iter, Compare *);
}

#pragma always_inline on
static inline bool LessR(const Iter &a, const Iter &b) { return a.p < b.p; }

extern "C" void QuickSort(Iter first, Iter last,
                                            Compare comp) {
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
    IteratorAdd(&i, &first, target_020c0504 % 5 + n / 4);
    if (++target_020c0504 >= 5)
      target_020c0504 = -4;
    IteratorAdd(&j, &first, target_020c0504 % 5 + n * 3 / 4);
    if (++target_020c0504 >= 5)
      target_020c0504 = -4;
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
      SwapWords_02010af4(i.p, j.p);
      ++i.p;
      for (;;) {
        while (comp(*i.p, *piv.p))
          ++i.p;
        do {
          --j.p;
        } while (!comp(*j.p, *piv.p));
        if (i.p >= j.p)
          break;
        SwapWords_02010af4(i.p, j.p);
        ++i.p;
      }
    }
    if (i.p == first.p) {
      SwapWords_02010af4(i.p, piv.p);
      ++i.p;
      j = last;
      --j.p;
      if (!comp(*first.p, *j.p)) {
        while (i.p != last.p && !comp(*first.p, *i.p))
          ++i.p;
        if (i.p < j.p)
          SwapWords_02010af4(i.p, j.p);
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
          SwapWords_02010af4(i.p, j.p);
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
