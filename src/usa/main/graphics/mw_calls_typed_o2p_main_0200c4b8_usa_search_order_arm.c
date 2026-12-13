/* 0x020b3d50: the runtime's signed 64-bit division (_ll_div). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LinearInterpolate main_0200c4b8_usa_search_order
/* NAMES END */
extern long long target_020b3d50(long long, long long);

/* Maps `x` in [start, end] linearly onto [first, last], with a 64-bit
 * product. */
int LinearInterpolate(int x, int start, int end, int first, int last) {
  long long product = (long long)(last - first) * (x - start);
  return (int)((long long)first +
               target_020b3d50(product, (long long)(end - start)));
}
