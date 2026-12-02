extern "C" {
int target_0200c4e8(int, int, int, int, int);
int target_0200c51c(int, int, int, int, int);
int target_0200c574(int, int, int, int, int);
int target_0200c614(int, int, int, int, int);
int target_0200c6c0(int, int, int, int, int);
int target_0200c734(int, int, int, int, int);
int target_0200c8a8(int, int, int, int, int);
int target_0200ca50(int, int, int, int, int);
int target_0200cab0(int, int, int, int, int);
}

extern "C" int main_0200cb10_usa_EvaluateAnimationCurve(int mode, int x,
                                                        int start, int end,
                                                        int first, int last) {
  switch (mode) {
  case 0:
    return first;
  case 1:
    return first + (long long)(last - first) * (x - start) / (end - start);
  case 2:
    return target_0200c4e8(x, start, end, first, last);
  case 3:
    return target_0200c51c(x, start, end, first, last);
  case 4:
    return target_0200c4e8(end - (x - start), start, end, last, first);
  case 5:
    return target_0200c51c(end - (x - start), start, end, last, first);
  case 6:
    return target_0200c574(x, start, end, first, last);
  case 7:
    return target_0200c614(x, start, end, first, last);
  case 8:
    return target_0200c6c0(x, start, end, first, last);
  case 9:
    return target_0200c734(x, start, end, first, last);
  case 10:
    return target_0200c8a8(x, start, end, first, last);
  case 11:
    return target_0200ca50(x, start, end, first, last);
  case 12:
    return target_0200cab0(x, start, end, first, last);
  }
  return 0;
}
