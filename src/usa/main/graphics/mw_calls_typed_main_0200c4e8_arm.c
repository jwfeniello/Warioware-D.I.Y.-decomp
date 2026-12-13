/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* 0x020b3d50: the runtime's signed 64-bit division (_ll_div); declared
 * without a prototype and called with the halves of its arguments, as the
 * retail code passes them. */
extern int target_020b3d50();

/* InterpolateQuadratic, motion curve 2 (MOTION_CURVE_EASE_IN): maps `x` in [start, end] onto
 * [first, last] by the square of the progress. */
int main_0200c4e8_usa_ast(int x, int start, int end, int first, int last)
{
  long long product;
  int range;
  range = (end - start) * (end - start);
  product = ((long long) (last - first)) * ((long long) ((x - start) * (x - start)));
  range = target_020b3d50((int) product, (int) (((unsigned long long) product) >> 0x20), range, range >> 0x1f);
  product = range;
  return first + product;
}
