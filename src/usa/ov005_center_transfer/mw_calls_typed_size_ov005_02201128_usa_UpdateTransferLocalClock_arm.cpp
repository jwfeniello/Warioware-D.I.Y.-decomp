/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferLocalClock ov005_02201128_usa_UpdateTransferLocalClock
#define DaysInTransferMonth target_021de52c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31A9 target_0202648c
/* NAMES END */
typedef unsigned U;
struct Date {
  U year, month, day, weekday;
};
struct Time {
  U hour, minute, second;
};
struct Transfer {
  char pad[0x754];
  Date date;
  Time time;
};
extern "C" {
extern Transfer *target_021a2b90;
int GetTransferContext_020263b8(), Transfer_GetByte31A9(int), target_02216590(Date *, Time *),
    DaysInTransferMonth(int, int);
}

extern "C" void UpdateTransferLocalClock() {
  if (Transfer_GetByte31A9(GetTransferContext_020263b8())) {
    Date date;
    Time time;
    if (target_02216590(&date, &time)) {
      {
        Date *out = &target_021a2b90->date;
        out->year = date.year;
        out->month = date.month;
        out->day = date.day;
        out->weekday = date.weekday;
      }
      {
        Time *out = &target_021a2b90->time;
        out->hour = time.hour;
        out->minute = time.minute;
        out->second = time.second;
      }
      int hour = target_021a2b90->time.hour - 8;
      while (target_021a2b90->time.minute >= 60) {
        target_021a2b90->time.minute -= 60;
        ++hour;
      }
      while (hour >= 24) {
        hour -= 24;
        target_021a2b90->date.day++;
        if (target_021a2b90->date.day >
            (U)DaysInTransferMonth(target_021a2b90->date.year + 2000,
                               target_021a2b90->date.month)) {
          target_021a2b90->date.day = 1;
          ++target_021a2b90->date.month;
          if (target_021a2b90->date.month > 12) {
            target_021a2b90->date.month = 1;
            ++target_021a2b90->date.year;
          }
        }
      }
      while (hour < 0) {
        hour += 24;
        --target_021a2b90->date.day;
        if (target_021a2b90->date.day < 1) {
          --target_021a2b90->date.month;
          if (target_021a2b90->date.month < 1) {
            target_021a2b90->date.month = 12;
            if (target_021a2b90->date.year)
              target_021a2b90->date.year--;
          }
          target_021a2b90->date.day = DaysInTransferMonth(
              target_021a2b90->date.year + 2000, target_021a2b90->date.month);
        }
      }
      target_021a2b90->time.hour = hour;
    }
  }
}
