/* 1 for a leap year, also the number of days it adds to February. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsLeapYear ov005_021de4e0_usa_IsLeapYear
/* NAMES END */
extern "C" int IsLeapYear(int year) {
  if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)
    return 1;
  return 0;
}
