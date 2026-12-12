/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LinearInterpolate main_0200c4b8_usa_search_order
/* NAMES END */
extern long long target_020b3d50(long long, long long);

int LinearInterpolate(int arg0, int arg1, int arg2, int arg3,
                                   int arg4) {
  long long product = (long long)(arg4 - arg3) * (arg0 - arg1);
  return (int)((long long)arg3 +
               target_020b3d50(product, (long long)(arg2 - arg1)));
}
