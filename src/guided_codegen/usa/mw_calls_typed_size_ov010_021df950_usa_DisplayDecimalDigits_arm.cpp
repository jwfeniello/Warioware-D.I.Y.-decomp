typedef unsigned char u8;
struct Digit {
  u8 before[200], animation[168];
};
extern "C" {
void target_0200ea20(Digit *, int), target_0200aa2c(u8 *, short);
}

extern "C" void ov010_021df950_usa_DisplayDecimalDigits(u8 *scene,
                                                        unsigned value,
                                                        int digits, int first) {
  Digit *ones = ((Digit *)(scene + 0x297c)) + first;
  target_0200ea20(ones, 1);
  target_0200aa2c(ones->animation, value % 10 + 173);
  for (int i = 1; i < digits; i++) {
    unsigned power = 1;
    for (int n = 0; n < i; n++)
      power *= 10;
    if (value < power) {
      target_0200ea20(((Digit *)(scene + 0x297c)) + (first + i), 0);
    } else {
      Digit *digit = ((Digit *)(scene + 0x297c)) + (first + i);
      target_0200ea20(digit, 1);
      target_0200aa2c(digit->animation, value / power % 10 + 173);
    }
  }
}
