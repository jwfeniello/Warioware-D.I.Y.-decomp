typedef unsigned char u8;
extern "C" {
void target_0200ea20(u8 *, int), target_02011960(u8 *, int, int);
int target_020b3f68(int, int);
}

extern "C" void ov002_021eb0c8_usa_DisplayMenuNumber(void *, u8 *widgets,
                                                     int digits, int number) {
  int started, divisor, last, j;
  if (number != -1) {
    divisor = 1;
    started = 0;
    for (int i = 1; i < digits; i++)
      divisor *= 10;
    for (int i = 0; i < digits; i++) {
      int digit = target_020b3f68(number, divisor);
      if (digit || started || divisor == 1) {
        started = 1;
        target_0200ea20(widgets + i * 368, 1);
        target_02011960(widgets + i * 368, 0, digit);
      } else
        target_0200ea20(widgets + i * 368, 0);
      number -= digit * divisor;
      divisor = target_020b3f68(divisor, 10);
    }
    return;
  }
  divisor = digits - 1;
  for (last = 0; last < divisor; last++)
    target_0200ea20(widgets + last * 368, 0);
  target_0200ea20(widgets + divisor * 368, 1);
  target_02011960(widgets + divisor * 368, 1, 0);
}
