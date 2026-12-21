/* 1 for a leap year, also the number of days it adds to February. */
extern "C" int IsLeapYear(int year) {
  if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
    return 1;
  return 0;
}
