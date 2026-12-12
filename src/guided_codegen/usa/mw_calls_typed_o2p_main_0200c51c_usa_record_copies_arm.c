/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CubicInterpolate main_0200c51c_usa_record_copies
/* NAMES END */
extern long long target_020b3d50(long long, long long);

int CubicInterpolate(int value, int low, int high, int start,
                                    int end) {
  int x = value - low, y = high - low;
  long long product = (long long)(end - start) * (x * x * x);
  return (int)((long long)start +
               target_020b3d50(product, (long long)(y * y * y)));
}
