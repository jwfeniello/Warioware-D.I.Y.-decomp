extern "C" int target_0200c51c(int, int, int, int, int);

extern "C" int main_0200cab0_usa_InterpolateCubicInOut(int x, int start,
                                                       int end, int first,
                                                       int last) {
  int mid = (start + end) / 2;
  if (x < mid)
    return target_0200c51c(x, start, mid, first, (first + last) / 2);
  x -= mid;
  return target_0200c51c(mid - x, 0, mid, last, (first + last) / 2);
}
