/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DaysInTransferMonth ov005_021de52c_usa_DaysInTransferMonth
#define IsLeapYear target_021de4e0
/* NAMES END */
struct MonthLengths {
  int days[12];
};
extern "C" {
extern const MonthLengths target_02203a7c;
int IsLeapYear(int);
}

extern "C" int DaysInTransferMonth(int year, int month) {
  if (month < 1 || month > 12)
    return 0;
  MonthLengths months = target_02203a7c;
  if (month != 2)
    return months.days[month - 1];
  return months.days[month - 1] + IsLeapYear(year);
}
