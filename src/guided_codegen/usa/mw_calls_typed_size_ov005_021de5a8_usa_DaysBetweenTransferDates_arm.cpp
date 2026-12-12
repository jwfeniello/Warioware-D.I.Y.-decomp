/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DaysBetweenTransferDates ov005_021de5a8_usa_DaysBetweenTransferDates
#define DaysInTransferMonth target_021de52c
#define SwapWords_021de774 target_021de774
#define IsLeapYear target_021de4e0
/* NAMES END */
extern "C" {
int IsLeapYear(int), DaysInTransferMonth(int, int);
void SwapWords_021de774(int *, int *);
}

extern "C" int DaysBetweenTransferDates(int y, int m, int d,
                                                           int y2, int m2,
                                                           int d2) {
  int days = 0, reverse = 0;
  if (y > y2 || (y == y2 && m > m2) || (y == y2 && m == m2 && d > d2)) {
    SwapWords_021de774(&y, &y2);
    SwapWords_021de774(&m, &m2);
    SwapWords_021de774(&d, &d2);
    reverse = 1;
  }
  if (y == y2) {
    if (m == m2)
      days = d2 - d;
    else {
      for (int month = m + 1; month <= m2 - 1; month++)
        days += DaysInTransferMonth(y, month);
      days += DaysInTransferMonth(y, m) - d;
      days += d2;
    }
  } else {
    for (int year = y + 1; year <= y2 - 1; year++)
      days += IsLeapYear(year) ? 366 : 365;
    for (int month = m + 1; month <= 12; month++)
      days += DaysInTransferMonth(y, month);
    days += DaysInTransferMonth(y, m) - d;
    for (int month = 1; month <= m2 - 1; month++)
      days += DaysInTransferMonth(y2, month);
    days += d2;
  }
  if (reverse)
    days *= -1;
  return days;
}
