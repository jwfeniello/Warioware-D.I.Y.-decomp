/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountDaysBetween ov005_021de5a8_usa_DaysBetweenTransferDates
#define GetDaysInMonth target_021de52c
#define SwapWords_021de774 target_021de774
#define IsLeapYear target_021de4e0
/* NAMES END */
extern "C" {
int IsLeapYear(int year), GetDaysInMonth(int year, int month);
void SwapWords_021de774(int *a, int *b);
}

/* The days from the first date to the second, negative when the second is
 * the earlier one. The store counts with it how long a game stays and
 * whether a challenge is open. */
extern "C" int CountDaysBetween(int year1, int month1, int day1, int year2, int month2,
                                        int day2) {
  int days = 0, reverse = 0;
  if (year1 > year2 || (year1 == year2 && month1 > month2) ||
      (year1 == year2 && month1 == month2 && day1 > day2)) {
    SwapWords_021de774(&year1, &year2);
    SwapWords_021de774(&month1, &month2);
    SwapWords_021de774(&day1, &day2);
    reverse = 1;
  }
  if (year1 == year2) {
    if (month1 == month2)
      days = day2 - day1;
    else {
      for (int month = month1 + 1; month <= month2 - 1; month++)
        days += GetDaysInMonth(year1, month);
      days += GetDaysInMonth(year1, month1) - day1;
      days += day2;
    }
  } else {
    /* whole years between, the rest of the first year, the start of the last */
    for (int year = year1 + 1; year <= year2 - 1; year++)
      days += IsLeapYear(year) ? 366 : 365;
    for (int month = month1 + 1; month <= 12; month++)
      days += GetDaysInMonth(year1, month);
    days += GetDaysInMonth(year1, month1) - day1;
    for (int month = 1; month <= month2 - 1; month++)
      days += GetDaysInMonth(year2, month);
    days += day2;
  }
  if (reverse)
    days *= -1;
  return days;
}
