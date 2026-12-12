/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayMenuNumber ov002_021eb0c8_usa_DisplayMenuNumber
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void SetControlVisibility(u8 *, int), SetEntryAnimation(u8 *, int, int);
int _s32_div_f(int, int);
}

extern "C" void DisplayMenuNumber(void *, u8 *widgets,
                                                     int digits, int number) {
  int started, divisor, last, j;
  if (number != -1) {
    divisor = 1;
    started = 0;
    for (int i = 1; i < digits; i++)
      divisor *= 10;
    for (int i = 0; i < digits; i++) {
      int digit = _s32_div_f(number, divisor);
      if (digit || started || divisor == 1) {
        started = 1;
        SetControlVisibility(widgets + i * 368, 1);
        SetEntryAnimation(widgets + i * 368, 0, digit);
      } else
        SetControlVisibility(widgets + i * 368, 0);
      number -= digit * divisor;
      divisor = _s32_div_f(divisor, 10);
    }
    return;
  }
  divisor = digits - 1;
  for (last = 0; last < divisor; last++)
    SetControlVisibility(widgets + last * 368, 0);
  SetControlVisibility(widgets + divisor * 368, 1);
  SetEntryAnimation(widgets + divisor * 368, 1, 0);
}
