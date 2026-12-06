typedef unsigned int u32;

// Random-pivot introsort step over 32-bit elements (MSL-style __sort).
typedef int (*Compare)(u32, u32);

struct Iter {
  u32 *p;
};

extern "C" {
extern int target_020c0504;
void target_02010be0(Iter, Iter, Compare *);
void target_02010c90(Iter *, const Iter *, int);
void target_02010ca0(Iter *, const Iter *, int);
void target_02010b08(Iter, Iter, Iter, Compare *);
void target_02010af4(u32 *, u32 *);
void target_0201071c(Iter, Iter, Compare *);
}

#pragma always_inline on
static inline bool LessR(const Iter &a, const Iter &b) { return a.p < b.p; }

extern "C" void main_0201034c_usa_QuickSort(Iter first, Iter last,
                                            Compare comp) {
  for (;;) {
    int n = last.p - first.p;
    if (n <= 1)
      return;
    if (n <= 20) {
      target_02010be0(first, last, &comp);
      return;
    }
    Iter i;
    Iter j;
    Iter piv;
    target_02010c90(&i, &first, target_020c0504 % 5 + n / 4);
    if (++target_020c0504 >= 5)
      target_020c0504 = -4;
    target_02010c90(&j, &first, target_020c0504 % 5 + n * 3 / 4);
    if (++target_020c0504 >= 5)
      target_020c0504 = -4;
    target_02010ca0(&piv, &last, 1);
    target_02010b08(i, j, piv, &comp);
    i = first;
    j = piv;
    while (comp(*i.p, *piv.p))
      ++i.p;
    do {
      --j.p;
    } while (i.p != j.p && !comp(*j.p, *piv.p));
    if (i.p < j.p) {
      target_02010af4(i.p, j.p);
      ++i.p;
      for (;;) {
        while (comp(*i.p, *piv.p))
          ++i.p;
        do {
          --j.p;
        } while (!comp(*j.p, *piv.p));
        if (i.p >= j.p)
          break;
        target_02010af4(i.p, j.p);
        ++i.p;
      }
    }
    if (i.p == first.p) {
      target_02010af4(i.p, piv.p);
      ++i.p;
      j = last;
      --j.p;
      if (!comp(*first.p, *j.p)) {
        while (i.p != last.p && !comp(*first.p, *i.p))
          ++i.p;
        if (i.p < j.p)
          target_02010af4(i.p, j.p);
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
          target_02010af4(i.p, j.p);
          ++i.p;
        }
      }
      first = i;
    } else if (i.p - first.p < last.p - i.p) {
      target_0201071c(first, i, &comp);
      first = i;
    } else {
      target_0201071c(i, last, &comp);
      last = i;
    }
  }
}
