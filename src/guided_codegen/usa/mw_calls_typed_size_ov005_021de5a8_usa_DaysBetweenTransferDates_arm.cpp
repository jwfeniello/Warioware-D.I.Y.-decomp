extern "C" {
int target_021de4e0(int), target_021de52c(int, int);
void target_021de774(int *, int *);
}

extern "C" int ov005_021de5a8_usa_DaysBetweenTransferDates(int y, int m, int d,
                                                           int y2, int m2,
                                                           int d2) {
  int days = 0, reverse = 0;
  if (y > y2 || (y == y2 && m > m2) || (y == y2 && m == m2 && d > d2)) {
    target_021de774(&y, &y2);
    target_021de774(&m, &m2);
    target_021de774(&d, &d2);
    reverse = 1;
  }
  if (y == y2) {
    if (m == m2)
      days = d2 - d;
    else {
      for (int month = m + 1; month <= m2 - 1; month++)
        days += target_021de52c(y, month);
      days += target_021de52c(y, m) - d;
      days += d2;
    }
  } else {
    for (int year = y + 1; year <= y2 - 1; year++)
      days += target_021de4e0(year) ? 366 : 365;
    for (int month = m + 1; month <= 12; month++)
      days += target_021de52c(y, month);
    days += target_021de52c(y, m) - d;
    for (int month = 1; month <= m2 - 1; month++)
      days += target_021de52c(y2, month);
    days += d2;
  }
  if (reverse)
    days *= -1;
  return days;
}
