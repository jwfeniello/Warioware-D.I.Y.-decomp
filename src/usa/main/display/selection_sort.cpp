typedef unsigned int u32;

/* A vector iterator over 32-bit elements (container children). Retail's is a
 * class with constructors: without them the copies below stay in registers. */
struct SortIterator {
  u32 *p;
  SortIterator() {}
  SortIterator(u32 *position) : p(position) {}
  u32 &operator*() const { return *p; }
  SortIterator &operator++() {
    ++p;
    return *this;
  }
  SortIterator &operator--() {
    --p;
    return *this;
  }
};

/* The element comparison: nonzero when a sorts before b. */
struct Compare {
  int (*less)(u32 a, u32 b);
};

extern "C" void SwapObjectPointers(u32 *, u32 *);

#pragma always_inline on
static inline bool operator==(const SortIterator &a, const SortIterator &b) { return a.p == b.p; }
static inline bool operator!=(const SortIterator &a, const SortIterator &b) { return a.p != b.p; }

/* std::min_element: the first of the least elements. */
static inline SortIterator MinElement(SortIterator first, SortIterator last, Compare &compare) {
  SortIterator least = first;
  if (first != last)
    for (++first; first != last; ++first)
      if (compare.less(*first, *least))
        least = first;
  return least;
}

/* The MSL std::sort of a short range, of up to 20 elements, for QuickSort: the
 * least of the elements left goes to the front each time. */
extern "C" void SelectionSort(SortIterator first, SortIterator last, Compare &compare) {
  if (first == last)
    return;
  SortIterator end = last;
  --end;
  for (; first != end; ++first) {
    SortIterator least = MinElement(first, last, compare);
    if (least != first)
      SwapObjectPointers(&*least, &*first);
  }
}
