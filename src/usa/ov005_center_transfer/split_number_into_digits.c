extern int _s32_div_f();
/* Writes the lowest `count` decimal digits of `number` to `digits`, the
 * ones first. */
void SplitNumberIntoDigits(void *digits, unsigned int count, unsigned int number)
{
  unsigned int i;
  unsigned int rest;
  for (i = 0; i < count; ++i) {
    /* called as an external function: `/` compiles to another routine */
    rest = _s32_div_f(number, 10);
    *((unsigned int *)digits + i) = number - 10 * rest;
    number = rest;
  }
}
