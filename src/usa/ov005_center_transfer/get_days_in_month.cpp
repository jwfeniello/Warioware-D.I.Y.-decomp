struct MonthLengths {
  int days[12];
};
extern "C" {
extern const MonthLengths gCenterMonthLengths; /* 31, 28, 31 ... */
#include "wwdiy/decls/ov005_center_transfer.h"
}

/* The number of days of a month (1-12) of a year; 0 for any other month. */
extern "C" int GetDaysInMonth(int year, int month) {
  if (month < 1 || month > 12)
    return 0;
  MonthLengths months = gCenterMonthLengths;
  if (month != 2)
    return months.days[month - 1];
  return months.days[month - 1] + IsLeapYear(year);
}
