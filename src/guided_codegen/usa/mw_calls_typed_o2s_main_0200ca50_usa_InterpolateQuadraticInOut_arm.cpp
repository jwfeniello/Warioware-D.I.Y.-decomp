extern "C" int target_0200c4e8(int, int, int, int, int);

extern "C" int main_0200ca50_usa_InterpolateQuadraticInOut(int x, int start,
                                                           int end, int first,
                                                           int last) {
  int mid = (start + end) / 2;
  if (x < mid)
    return target_0200c4e8(x, start, mid, first, (first + last) / 2);
  x -= mid;
  return target_0200c4e8(mid - x, 0, mid, last, (first + last) / 2);
}
